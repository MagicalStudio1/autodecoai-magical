#include "LayoutAnalyzer.hpp"
#include <fmt/format.h>
#include <algorithm>
#include <cmath>
#include <queue>
#include <set>

using namespace geode::prelude;

namespace autodeco {

namespace {
bool isHazardObjectId(int id) { return id == 8 || id == 39 || id == 103 || id == 392; }
bool isOrbObjectId(int id) { return id == 36 || id == 84 || id == 141 || id == 1022 || id == 1330 || id == 1333; }
bool isPortalObjectId(int id) { return id == 10 || id == 11 || id == 12 || id == 13 || id == 47 || id == 111 || id == 660 || id == 745; }
std::pair<int, int> toKey(GridCoord c) { return {c.col, c.row}; }
} // namespace

std::string LayoutReport::toSummaryJson() const {
    return fmt::format(
        R"({{"gridSize":30,"blocks":{},"spikes":{},"orbs":{},"portals":{},"exposedEdges":{},"coreCells":{},"clusters":{},"safeAir":{}}})",
        blockCount, spikeCount, orbCount, portalCount, exposedEdges, coreCells, clusterCount, safeAirSlots.size()
    );
}

LayoutReport LayoutAnalyzer::analyze(CCArray* objects, bool selectedOnly, CCArray* selectedObjects) {
    LayoutReport report;
    CCArray* target = (selectedOnly && selectedObjects && selectedObjects->count() > 0) ? selectedObjects : objects;
    if (!target || target->count() == 0) return report;

    std::set<std::pair<int, int>> blockSet, occupiedSet;
    std::vector<std::pair<GridCoord, CCPoint>> rawBlocks;

    for (auto* obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;
        auto pos = obj->getPosition();
        GridCoord c{static_cast<int>(std::round((pos.x - 15.f) / kGridSize)), static_cast<int>(std::round((pos.y - 15.f) / kGridSize))};
        occupiedSet.insert(toKey(c));
        if (obj->m_objectType == GameObjectType::Solid) blockSet.insert(toKey(c));
    }

    bool firstBounds = true;
    for (auto* obj : CCArrayExt<GameObject*>(target)) {
        if (!obj) continue;
        auto pos = obj->getPosition();
        GridCoord c{static_cast<int>(std::round((pos.x - 15.f) / kGridSize)), static_cast<int>(std::round((pos.y - 15.f) / kGridSize))};
        if (firstBounds) {
            report.minCol = report.maxCol = c.col;
            firstBounds = false;
        } else {
            report.minCol = std::min(report.minCol, c.col);
            report.maxCol = std::max(report.maxCol, c.col);
        }

        if (obj->m_objectType == GameObjectType::Solid) {
            rawBlocks.push_back({c, pos});
            report.blockCount++;
        } else if (isHazardObjectId(obj->m_objectID)) {
            report.markers.push_back({obj->m_objectID, c, pos, true, false, false});
            report.spikeCount++;
        } else if (isPortalObjectId(obj->m_objectID)) {
            report.markers.push_back({obj->m_objectID, c, pos, false, true, false});
            report.portalCount++;
        } else if (isOrbObjectId(obj->m_objectID)) {
            report.markers.push_back({obj->m_objectID, c, pos, false, false, true});
            report.orbCount++;
        }
    }

    std::set<std::pair<int, int>> activeKeys;
    for (auto const& [c, _] : rawBlocks) activeKeys.insert(toKey(c));

    std::set<std::pair<int, int>> visited;
    for (auto const& [coord, center] : rawBlocks) {
        EdgeMask mask{
            !blockSet.contains({coord.col, coord.row + 1}),
            !blockSet.contains({coord.col, coord.row - 1}),
            !blockSet.contains({coord.col - 1, coord.row}),
            !blockSet.contains({coord.col + 1, coord.row})
        };
        report.exposedEdges += (mask.top ? 1 : 0) + (mask.bottom ? 1 : 0) + (mask.left ? 1 : 0) + (mask.right ? 1 : 0);
        if (mask.isCore()) report.coreCells++;

        int clusterId = report.clusterCount;
        if (!visited.contains(toKey(coord))) {
            report.clusterCount++;
            clusterId = report.clusterCount;
            std::queue<GridCoord> q;
            q.push(coord);
            visited.insert(toKey(coord));
            while (!q.empty()) {
                auto curr = q.front(); q.pop();
                static constexpr int dx[4] = {1, -1, 0, 0};
                static constexpr int dy[4] = {0, 0, 1, -1};
                for (int i = 0; i < 4; ++i) {
                    GridCoord n{curr.col + dx[i], curr.row + dy[i]};
                    auto nk = toKey(n);
                    if (activeKeys.contains(nk) && !visited.contains(nk)) {
                        visited.insert(nk);
                        q.push(n);
                    }
                }
            }
        }
        report.blocks.push_back({coord, center, mask, clusterId});
    }

    for (int col = report.minCol; col <= report.maxCol; col += 1) {
        for (int row = 1; row <= 10; row += 2) {
            if (occupiedSet.contains({col, row})) continue;
            bool nearHazard = false;
            for (auto const& m : report.markers) {
                if (m.isHazard && std::abs(m.coord.col - col) <= 1 && std::abs(m.coord.row - row) <= 1) {
                    nearHazard = true;
                    break;
                }
            }
            if (nearHazard) continue;
            int z = ((col + row) % 3 == 0) ? -5 : ((col + row) % 2 == 0 ? -3 : -1);
            report.safeAirSlots.push_back({{col, row}, ccp(col * kGridSize + 15.f, row * kGridSize + 15.f), z});
        }
    }

    return report;
}

} // namespace autodeco
