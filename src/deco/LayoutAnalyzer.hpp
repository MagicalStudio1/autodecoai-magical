#pragma once

#include <Geode/binding/GameObject.hpp>
#include <cocos2d.h>
#include <string>
#include <utility>
#include <vector>

namespace autodeco {

struct GridCoord {
    int col = 0;
    int row = 0;
    bool operator==(GridCoord const& other) const = default;
};

struct EdgeMask {
    bool top = false;
    bool bottom = false;
    bool left = false;
    bool right = false;
    bool isCore() const { return !top && !bottom && !left && !right; }
};

struct AnalyzedBlock {
    GridCoord coord;
    cocos2d::CCPoint center;
    EdgeMask edges;
    int clusterId = 0;
};

struct AnalyzedMarker {
    int objectId = 0;
    GridCoord coord;
    cocos2d::CCPoint center;
    bool isHazard = false;
    bool isPortal = false;
    bool isOrb = false;
};

struct AirSlot {
    GridCoord coord;
    cocos2d::CCPoint center;
    int zIndex = -1;
};

struct LayoutReport {
    int blockCount = 0;
    int spikeCount = 0;
    int orbCount = 0;
    int portalCount = 0;
    int exposedEdges = 0;
    int coreCells = 0;
    int clusterCount = 0;
    int minCol = 0;
    int maxCol = 0;
    std::vector<AnalyzedBlock> blocks;
    std::vector<AnalyzedMarker> markers;
    std::vector<AirSlot> safeAirSlots;

    std::string toSummaryJson() const;
};

class LayoutAnalyzer {
public:
    static constexpr float kGridSize = 30.f;
    static LayoutReport analyze(cocos2d::CCArray* objects, bool selectedOnly, cocos2d::CCArray* selectedObjects);
};

} // namespace autodeco
