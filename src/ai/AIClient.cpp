#include "AIClient.hpp"
#include <matjson.hpp>

using namespace geode::prelude;

namespace autodeco {

namespace {
Rgb parseHex(std::string const& hex, Rgb fallback) {
    if (hex.size() < 6) return fallback;
    std::string clean = hex[0] == '#' ? hex.substr(1) : hex;
    if (clean.size() != 6) return fallback;
    try {
        unsigned int val = std::stoul(clean, nullptr, 16);
        return {
            static_cast<uint8_t>((val >> 16) & 0xFF),
            static_cast<uint8_t>((val >> 8) & 0xFF),
            static_cast<uint8_t>(val & 0xFF)
        };
    } catch (...) {
        return fallback;
    }
}
} // namespace

void AIClient::requestPalette(AIRequestParams const& params, Callback cb) {
    auto fallbackPreset = findStylePreset(params.styleKey);

    if (params.apiKey.empty() || params.prompt.empty()) {
        cb(std::nullopt, "Offline local preset applied.");
        return;
    }

    std::string url = params.customEndpoint;
    if (params.provider == "gemini") {
        url = "https://generativelanguage.googleapis.com/v1beta/models/gemini-2.5-flash:generateContent?key=" + params.apiKey;
    } else if (params.provider == "openai" && url.empty()) {
        url = "https://api.openai.com/v1/chat/completions";
    }

    std::string instruction =
        "Return JSON only with hex keys: base, outline, glow, detail, ambient. "
        "Style: " + params.styleKey + ". Layout: " + params.layoutSummaryJson +
        ". Prompt: " + params.prompt;

    auto makeArray = [](std::initializer_list<matjson::Value> items) {
        auto arr = matjson::Value::array();
        for (auto const& item : items) arr.push(item);
        return arr;
    };

    web::WebRequest req;
    req.header("Content-Type", "application/json");
    if (params.provider != "gemini") {
        req.header("Authorization", "Bearer " + params.apiKey);
        matjson::Value body = matjson::makeObject({
            {"model", "gpt-4o-mini"},
            {"messages", makeArray({
                matjson::makeObject({{"role", "user"}, {"content", instruction}})
            })}
        });
        req.bodyJSON(body);
    } else {
        matjson::Value body = matjson::makeObject({
            {"contents", makeArray({
                matjson::makeObject({
                    {"parts", makeArray({
                        matjson::makeObject({{"text", instruction}})
                    })}
                })
            })}
        });
        req.bodyJSON(body);
    }

    m_listener.spawn(
        req.post(url),
        [fallbackPreset, cb = std::move(cb)](web::WebResponse res) {
            if (!res.ok()) {
                cb(std::nullopt, "API unavailable, reverted to local generator.");
                return;
            }
            auto textRes = res.string();
            if (!textRes) {
                cb(std::nullopt, "Invalid response body, reverted to local generator.");
                return;
            }
            auto parsed = matjson::parse(textRes.unwrap());
            if (!parsed) {
                cb(std::nullopt, "Non-JSON reply, reverted to local generator.");
                return;
            }

            StylePalette palette = fallbackPreset.palette;
            auto root = parsed.unwrap();
            if (root.contains("base")) palette.base = parseHex(root["base"].asString().unwrapOr(""), palette.base);
            if (root.contains("outline")) palette.outline = parseHex(root["outline"].asString().unwrapOr(""), palette.outline);
            if (root.contains("glow")) palette.glow = parseHex(root["glow"].asString().unwrapOr(""), palette.glow);
            if (root.contains("detail")) palette.detail = parseHex(root["detail"].asString().unwrapOr(""), palette.detail);
            if (root.contains("ambient")) palette.ambient = parseHex(root["ambient"].asString().unwrapOr(""), palette.ambient);
            cb(palette, "Cloud AI palette applied.");
        }
    );
}

} // namespace autodeco
