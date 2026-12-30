#pragma once
#include "devices.h"

namespace earbud_display {

// Keep the old SplitEarbuds DWORD values and the default for new users.
enum class Mode : unsigned { Single = 0, Separate = 1, PairAndCase = 2 };

inline Mode FromSetting(unsigned value) {
    return value == 0 ? Mode::Single : value == 2 ? Mode::PairAndCase : Mode::Separate;
}

// Use the lower reported level, never the case. A single docked bud
// must not make the pair look like it's charging while the other is in use.
inline BatteryComponent Pair(const BatteryComponent& left, const BatteryComponent& right) {
    if (left.percent < 0) return right;
    if (right.percent < 0) return left;
    const auto full = [](const BatteryComponent& b) { return b.full || (b.charging && b.percent == 100); };
    BatteryComponent pair;
    pair.percent = left.percent < right.percent ? left.percent : right.percent;
    pair.full = full(left) && full(right);
    pair.charging = !pair.full && (left.charging || full(left)) && (right.charging || full(right));
    return pair;
}

}  // namespace earbud_display
