#include "AutoDecoEngine.hpp"
#include "ObjectCatalog.hpp"
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/UndoObject.hpp>
#include <cocos2d.h>
#include <cmath>

using namespace geode::prelude;

namespace autodeco {

DecoBuildResult AutoDecoEngine::generate(
    EditorUI* ui,
    DecoOptions const& options,
    std::optional<StylePalette> const& aiPaletteOverride
) {
    DecoBuildResult result;
    if (!ui || !ui->m_editorLayer) return result;

    auto preset = findStylePreset(options.styleKey);
    StylePalette palette = aiPaletteOverride.value_or(preset.palette);
    bool isHeavy = options.complexity != ComplexityTier::STANDARD;
    bool isOverdetail = options.complexity == ComplexityTier::OVERDETAIL;

    result.report = LayoutAnalyzer::analyze(
        ui->m_editorLayer->m_objects,
        options.selectedOnly,
        ui->m_selectedObjects
    );
    auto& out = result.serializedObjects;

    // 0. Volumetric light shafts & speed lines (B5, Group 502/500)
    if (options.volumetricRays && options.airDetails) {
        int rayCount = isOverdetail ? 6 : 4;
        for (int i = 0; i < rayCount; ++i) {
            float x = (result.report.minCol + i * 5) * LayoutAnalyzer::kGridSize;
            out.push_back(ObjectCatalog::serializeObject({1, x, 240.f, 22, ZLayer::B5, 2.2f, -22.f, true, 502}));
        }
    }

    // 1. Sub-structures: Support pillars beneath floating blocks & hanging chains (B4)
    if (options.subStructures) {
        for (auto const& b : result.report.blocks) {
            if (b.edges.bottom && b.coord.row > 0 && (b.coord.col % (isOverdetail ? 2 : 3) == 0)) {
                for (int r = b.coord.row - 1; r >= 0; --r) {
                    out.push_back(ObjectCatalog::serializeObject({
                        1, b.center.x, r * LayoutAnalyzer::kGridSize + 15.f, 23, ZLayer::B4, 0.72f, 0.f, false
                    }));
                }
            }
            if (b.edges.top && b.coord.row >= 7 && (isOverdetail || b.coord.col % 2 == 1)) {
                out.push_back(ObjectCatalog::serializeObject({
                    1, b.center.x, b.center.y + 45.f, 24, ZLayer::B4, 0.45f, 0.f, false
                }));
            }
        }
    }

    // 2. Base fill, beveled double cores, rivets & glass sheen (T1)
    if (options.coreFill) {
        for (auto const& b : result.report.blocks) {
            out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y, 20, ZLayer::T1, 1.f, 0.f, false}));
            out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y, 23, ZLayer::T1, b.edges.isCore() ? 0.82f : 0.64f, 0.f, b.edges.isCore() && preset.blending}));
            if (isHeavy) {
                // Micro corner rivets / cross-bracing plate
                out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y, 21, ZLayer::T1, 0.18f, 45.f, preset.blending}));
            }
            if (isOverdetail && b.edges.top) {
                // Glass specular slash
                out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y, 21, ZLayer::T1, 0.88f, 45.f, true}));
            }
        }
    }

    // 3. Double outer borders, inner glow lips & L-brackets (T2)
    if (options.outlines) {
        for (auto const& b : result.report.blocks) {
            if (b.edges.top) {
                out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y + 13.f, 21, ZLayer::T2, 1.f, 0.f, preset.blending}));
                if (isHeavy) out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y + 9.5f, 22, ZLayer::T2, 0.9f, 0.f, true}));
            }
            if (b.edges.bottom) {
                out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y - 13.f, 21, ZLayer::T2, 1.f, 0.f, preset.blending}));
                if (isHeavy) out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y - 9.5f, 22, ZLayer::T2, 0.9f, 0.f, true}));
            }
            if (b.edges.left) out.push_back(ObjectCatalog::serializeObject({1, b.center.x - 13.f, b.center.y, 21, ZLayer::T2, 1.f, 90.f, preset.blending}));
            if (b.edges.right) out.push_back(ObjectCatalog::serializeObject({1, b.center.x + 13.f, b.center.y, 21, ZLayer::T2, 1.f, 90.f, preset.blending}));
            if (isOverdetail && (b.edges.top && (b.edges.left || b.edges.right))) {
                out.push_back(ObjectCatalog::serializeObject({1, b.center.x, b.center.y + 13.f, 22, ZLayer::T2, 0.34f, 45.f, true}));
            }
        }
    }

    // 4. Multi-ring hazard halos & orbital interactable rings (B3 / T2)
    if (options.hazardGlow) {
        for (auto const& m : result.report.markers) {
            float scale = m.isPortal ? 2.2f : (m.isOrb ? 1.8f : (isOverdetail ? 1.85f : 1.45f));
            out.push_back(ObjectCatalog::serializeObject({1, m.center.x, m.center.y, 22, ZLayer::B3, scale, m.isOrb ? 45.f : 0.f, true, m.isPortal ? 501 : 0}));
            if (m.isHazard && isHeavy) {
                out.push_back(ObjectCatalog::serializeObject({1, m.center.x, m.center.y - 3.f, 21, ZLayer::T2, 0.55f, 0.f, true}));
            }
        }
    }

    // 5. Dense air gears (Group 501 rotating) & floating embers (Group 500 moving)
    if (options.airDetails) {
        size_t limit = static_cast<size_t>(result.report.safeAirSlots.size() * (isOverdetail ? 0.95f : 0.65f));
        for (size_t i = 0; i < result.report.safeAirSlots.size() && i < limit; ++i) {
            auto const& slot = result.report.safeAirSlots[i];
            ZLayer z = slot.zIndex <= -5 ? ZLayer::B5 : (slot.zIndex <= -3 ? ZLayer::B4 : ZLayer::B3);
            bool isGear = (i % 3 == 0);
            out.push_back(ObjectCatalog::serializeObject({
                1, slot.center.x, slot.center.y, 24, z, isGear ? 1.5f : 0.32f, isGear ? 22.5f : 45.f, preset.blending, isGear ? 501 : 500
            }));
        }
    }

    // 6. Full Demon Trigger Suite: Color (20–24), Pulse, Move (500), Rotate (501), Alpha (502), Shake (503)
    if (options.autoTriggers) {
        float baseX = result.report.minCol * LayoutAnalyzer::kGridSize;
        float triggerY = 390.f;
        out.push_back(ObjectCatalog::serializeColorTrigger({baseX, triggerY, 20, palette.base, 0.15f, false}));
        out.push_back(ObjectCatalog::serializeColorTrigger({baseX + 30.f, triggerY, 21, palette.outline, 0.15f, preset.blending}));
        out.push_back(ObjectCatalog::serializeColorTrigger({baseX + 60.f, triggerY, 22, palette.glow, 0.15f, true}));
        out.push_back(ObjectCatalog::serializeColorTrigger({baseX + 90.f, triggerY, 23, palette.detail, 0.15f, false}));
        out.push_back(ObjectCatalog::serializeColorTrigger({baseX + 120.f, triggerY, 24, palette.ambient, 0.15f, preset.blending}));

        if (options.extraTriggers) {
            out.push_back(ObjectCatalog::serializeMoveTrigger({baseX + 150.f, triggerY, 500, 0.f, 18.f, 2.2f}));
            out.push_back(ObjectCatalog::serializeRotateTrigger({baseX + 180.f, triggerY, 501, 360.f, 4.0f}));
            out.push_back(ObjectCatalog::serializeAlphaTrigger({baseX + 210.f, triggerY, 502, 0.35f, 0.5f}));
            for (auto const& m : result.report.markers) {
                if (m.isPortal) {
                    out.push_back(ObjectCatalog::serializeShakeTrigger({m.center.x, triggerY, 1.8f, 0.08f, 0.35f}));
                }
            }
        }

        float maxX = result.report.maxCol * LayoutAnalyzer::kGridSize;
        for (float px = baseX + 240.f; px <= maxX; px += 210.f) {
            out.push_back(ObjectCatalog::serializePulseTrigger({px, triggerY, 22, palette.glow, 0.05f, 0.08f, 0.35f}));
        }
    }

    result.createdCount = static_cast<int>(out.size());
    return result;
}

int AutoDecoEngine::applyToEditor(EditorUI* ui, DecoBuildResult const& result) {
    if (!ui || !ui->m_editorLayer || result.serializedObjects.empty()) return 0;

    std::string batch;
    for (auto const& str : result.serializedObjects) {
        if (str.empty()) continue;
        batch += str;
        batch.push_back(';');
    }
    if (batch.empty()) return 0;

    auto spawnBatch = [](auto* layer, gd::string const& data) -> CCArray* {
        if constexpr (requires { layer->createObjectsFromString(data, true, false); }) {
            return layer->createObjectsFromString(data, true, false);
        } else if constexpr (requires { layer->createObjectsFromString(data, true); }) {
            return layer->createObjectsFromString(data, true);
        } else {
            return layer->createObjectsFromString(data);
        }
    };

    auto* created = spawnBatch(ui->m_editorLayer, gd::string(batch));
    if (created && created->count() > 0) {
        auto* undo = UndoObject::createWithArray(created, UndoCommand::Paste);
        if (undo) {
            ui->m_editorLayer->m_undoObjects->addObject(undo);
        }
        ui->selectObjects(created, true);
        ui->updateButtons();
        return static_cast<int>(created->count());
    }

    return 0;
}

} // namespace autodeco
