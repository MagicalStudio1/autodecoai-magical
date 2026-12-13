#include "StylePresets.hpp"

namespace autodeco {

std::array<StylePreset, 8> const& getStylePresets() {
    static std::array<StylePreset, 8> const kPresets = {{
        {
            StyleId::MODERN_CLEAN, "modern-clean", "Modern Clean",
            { { 30, 41, 59 }, { 248, 250, 252 }, { 56, 189, 248 }, { 71, 85, 105 }, { 148, 163, 184 } },
            0.42f, 0.25f, 0.45f, 0.20f, false
        },
        {
            StyleId::NEON_GLOW, "neon-glow", "Neon Glow",
            { { 9, 13, 22 }, { 34, 211, 238 }, { 244, 114, 182 }, { 30, 27, 75 }, { 56, 189, 248 } },
            0.85f, 0.80f, 0.65f, 0.35f, true
        },
        {
            StyleId::CYBER_TECH, "cyber-tech", "Cyber Tech",
            { { 15, 23, 42 }, { 14, 165, 233 }, { 20, 184, 166 }, { 30, 58, 95 }, { 56, 189, 248 } },
            0.68f, 0.60f, 0.72f, 0.65f, true
        },
        {
            StyleId::CORE_OVERDETAIL, "core-overdetail", "Core / Overdetail",
            { { 24, 24, 27 }, { 226, 232, 240 }, { 245, 158, 11 }, { 63, 63, 70 }, { 252, 211, 77 } },
            0.76f, 0.70f, 0.95f, 0.85f, true
        },
        {
            StyleId::SYNTHWAVE_RETRO, "synthwave-retro", "Synthwave / Retro",
            { { 30, 16, 48 }, { 255, 95, 162 }, { 253, 186, 116 }, { 88, 28, 135 }, { 251, 113, 133 } },
            0.80f, 0.72f, 0.70f, 0.40f, true
        },
        {
            StyleId::CRYSTAL_NATURE, "crystal-nature", "Crystal / Nature",
            { { 11, 36, 30 }, { 52, 211, 153 }, { 110, 231, 183 }, { 17, 94, 89 }, { 167, 243, 208 } },
            0.62f, 0.45f, 0.60f, 0.25f, true
        },
        {
            StyleId::MINIMAL_MONO, "minimal-mono", "Minimal Mono",
            { { 23, 23, 23 }, { 250, 250, 250 }, { 225, 29, 72 }, { 46, 46, 46 }, { 115, 115, 115 } },
            0.45f, 0.35f, 0.32f, 0.15f, false
        },
        {
            StyleId::HELL_CRIMSON, "hell-crimson", "Hell / Crimson",
            { { 31, 8, 10 }, { 239, 68, 68 }, { 251, 146, 60 }, { 127, 29, 29 }, { 248, 113, 113 } },
            0.90f, 0.95f, 0.78f, 0.60f, true
        }
    }};
    return kPresets;
}

StylePreset const& findStylePreset(std::string_view key) {
    for (auto const& preset : getStylePresets()) {
        if (preset.key == key) return preset;
    }
    return getStylePresets()[0];
}

StylePreset const& findStylePreset(StyleId id) {
    for (auto const& preset : getStylePresets()) {
        if (preset.id == id) return preset;
    }
    return getStylePresets()[0];
}

} // namespace autodeco
