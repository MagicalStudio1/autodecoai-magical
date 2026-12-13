#pragma once

#include "../deco/StylePresets.hpp"
#include <Geode/utils/web.hpp>
#include <functional>
#include <optional>
#include <string>

namespace autodeco {

struct AIRequestParams {
    std::string provider = "gemini"; // gemini | openai | custom
    std::string apiKey;
    std::string customEndpoint;
    std::string styleKey = "neon-glow";
    std::string prompt;
    std::string layoutSummaryJson;
};

class AIClient {
public:
    using Callback = std::function<void(std::optional<StylePalette> palette, std::string note)>;

    void requestPalette(AIRequestParams const& params, Callback cb);

private:
    geode::async::TaskHolder<geode::utils::web::WebResponse> m_listener;
};

} // namespace autodeco
