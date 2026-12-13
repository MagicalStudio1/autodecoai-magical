#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace autodeco {

struct Rgb {
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
};

struct StylePalette {
    Rgb base;     // Channel 20: Block fill
    Rgb outline;  // Channel 21: Exposed outer edge & brackets
    Rgb glow;     // Channel 22: Accent glow, rays & hazard halo
    Rgb detail;   // Channel 23: Inner core motif & pillars
    Rgb ambient;  // Channel 24: Safe air particles, chains & gears
};

enum class StyleId {
    MODERN_CLEAN,
    NEON_GLOW,
    CYBER_TECH,
    CORE_OVERDETAIL,
    SYNTHWAVE_RETRO,
    CRYSTAL_NATURE,
    MINIMAL_MONO,
    HELL_CRIMSON
};

enum class ComplexityTier {
    STANDARD,
    DENSE,
    OVERDETAIL
};

struct StylePreset {
    StyleId id;
    std::string_view key;
    std::string_view name;
    StylePalette palette;
    float glowOpacity = 0.7f;
    float pulseStrength = 0.6f;
    float airDensity = 0.6f;
    float gearFrequency = 0.35f;
    bool blending = true;
};

std::array<StylePreset, 8> const& getStylePresets();
StylePreset const& findStylePreset(std::string_view key);
StylePreset const& findStylePreset(StyleId id);

} // namespace autodeco
