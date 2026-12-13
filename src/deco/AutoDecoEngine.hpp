#pragma once

#include "LayoutAnalyzer.hpp"
#include "StylePresets.hpp"
#include <Geode/binding/EditorUI.hpp>
#include <optional>
#include <string>
#include <vector>

namespace autodeco {

struct DecoOptions {
    bool selectedOnly = false;
    bool outlines = true;
    bool coreFill = true;
    bool subStructures = true;
    bool volumetricRays = true;
    bool hazardGlow = true;
    bool airDetails = true;
    bool autoTriggers = true;
    bool extraTriggers = true;
    ComplexityTier complexity = ComplexityTier::OVERDETAIL;
    std::string styleKey = "neon-glow";
    std::string prompt;
};

struct DecoBuildResult {
    int createdCount = 0;
    std::vector<std::string> serializedObjects;
    LayoutReport report;
};

class AutoDecoEngine {
public:
    static DecoBuildResult generate(
        EditorUI* ui,
        DecoOptions const& options,
        std::optional<StylePalette> const& aiPaletteOverride = std::nullopt
    );
    static int applyToEditor(EditorUI* ui, DecoBuildResult const& result);
};

} // namespace autodeco
