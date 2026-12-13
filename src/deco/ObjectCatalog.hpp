#pragma once

#include "StylePresets.hpp"
#include <string>

namespace autodeco {

enum class ZLayer : int {
    B5 = -5,
    B4 = -3,
    B3 = -1,
    T1 = 5,
    T2 = 9
};

struct SerializedObjectSpec {
    int objectId = 1;
    float x = 0.f;
    float y = 0.f;
    int colorChannel = 20;
    ZLayer zLayer = ZLayer::T1;
    float scale = 1.f;
    float rotation = 0.f;
    bool glowBlend = false;
    int groupId = 0; // Optional Group ID (500-503 for Move/Rotate/Alpha/Shake)
};

struct ColorTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    int targetChannel = 20;
    Rgb color;
    float duration = 0.15f;
    bool blending = false;
};

struct PulseTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    int targetChannel = 22;
    Rgb color;
    float fadeIn = 0.05f;
    float hold = 0.08f;
    float fadeOut = 0.35f;
};

struct MoveTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    int targetGroupId = 500;
    float moveX = 0.f;
    float moveY = 18.f;
    float duration = 2.2f;
};

struct RotateTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    int targetGroupId = 501;
    float degrees = 360.f;
    float duration = 4.0f;
};

struct AlphaTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    int targetGroupId = 502;
    float opacity = 0.35f;
    float duration = 0.5f;
};

struct ShakeTriggerSpec {
    float x = 0.f;
    float y = 0.f;
    float strength = 1.8f;
    float interval = 0.08f;
    float duration = 0.35f;
};

class ObjectCatalog {
public:
    static std::string serializeObject(SerializedObjectSpec const& spec);
    static std::string serializeColorTrigger(ColorTriggerSpec const& spec);
    static std::string serializePulseTrigger(PulseTriggerSpec const& spec);
    static std::string serializeMoveTrigger(MoveTriggerSpec const& spec);
    static std::string serializeRotateTrigger(RotateTriggerSpec const& spec);
    static std::string serializeAlphaTrigger(AlphaTriggerSpec const& spec);
    static std::string serializeShakeTrigger(ShakeTriggerSpec const& spec);
};

} // namespace autodeco
