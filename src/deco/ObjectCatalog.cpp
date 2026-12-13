#include "ObjectCatalog.hpp"
#include <fmt/format.h>
#include <cmath>

namespace autodeco {

std::string ObjectCatalog::serializeObject(SerializedObjectSpec const& spec) {
    std::string out = fmt::format(
        "1,{},2,{:.2f},3,{:.2f},21,{},24,{}",
        spec.objectId,
        spec.x,
        spec.y,
        spec.colorChannel,
        static_cast<int>(spec.zLayer)
    );
    if (std::fabs(spec.rotation) > 0.01f) {
        out += fmt::format(",6,{:.1f}", spec.rotation);
    }
    if (std::fabs(spec.scale - 1.f) > 0.01f) {
        out += fmt::format(",32,{:.2f}", spec.scale);
    }
    if (spec.glowBlend) {
        out += ",41,1";
    }
    if (spec.groupId > 0) {
        out += fmt::format(",57,{}", spec.groupId);
    }
    return out;
}

std::string ObjectCatalog::serializeColorTrigger(ColorTriggerSpec const& spec) {
    return fmt::format(
        "1,899,2,{:.2f},3,{:.2f},7,{},8,{},9,{},10,{:.2f},17,{},23,{}",
        spec.x, spec.y, spec.color.r, spec.color.g, spec.color.b,
        spec.duration, spec.blending ? 1 : 0, spec.targetChannel
    );
}

std::string ObjectCatalog::serializePulseTrigger(PulseTriggerSpec const& spec) {
    return fmt::format(
        "1,1006,2,{:.2f},3,{:.2f},7,{},8,{},9,{},45,{:.2f},46,{:.2f},47,{:.2f},51,{}",
        spec.x, spec.y, spec.color.r, spec.color.g, spec.color.b,
        spec.fadeIn, spec.hold, spec.fadeOut, spec.targetChannel
    );
}

std::string ObjectCatalog::serializeMoveTrigger(MoveTriggerSpec const& spec) {
    return fmt::format(
        "1,901,2,{:.2f},3,{:.2f},28,{:.1f},29,{:.1f},10,{:.2f},51,{}",
        spec.x, spec.y, spec.moveX, spec.moveY, spec.duration, spec.targetGroupId
    );
}

std::string ObjectCatalog::serializeRotateTrigger(RotateTriggerSpec const& spec) {
    return fmt::format(
        "1,1346,2,{:.2f},3,{:.2f},68,{:.1f},10,{:.2f},51,{}",
        spec.x, spec.y, spec.degrees, spec.duration, spec.targetGroupId
    );
}

std::string ObjectCatalog::serializeAlphaTrigger(AlphaTriggerSpec const& spec) {
    return fmt::format(
        "1,1007,2,{:.2f},3,{:.2f},35,{:.2f},10,{:.2f},51,{}",
        spec.x, spec.y, spec.opacity, spec.duration, spec.targetGroupId
    );
}

std::string ObjectCatalog::serializeShakeTrigger(ShakeTriggerSpec const& spec) {
    return fmt::format(
        "1,1520,2,{:.2f},3,{:.2f},75,{:.2f},84,{:.2f},10,{:.2f}",
        spec.x, spec.y, spec.strength, spec.interval, spec.duration
    );
}

} // namespace autodeco
