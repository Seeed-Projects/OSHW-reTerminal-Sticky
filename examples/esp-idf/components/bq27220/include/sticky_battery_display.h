#pragma once

#include <algorithm>

// Presentation only. Keep raw SOC for diagnostics and protection policies.
namespace sticky_battery_display {
inline int percent(int soc, int design_raw, int remaining_raw)
{
    if (soc < 0 || soc > 100) return -1;
    if (soc >= 20 || design_raw != 7500 || remaining_raw < 0 ||
        remaining_raw == 0xffff) return soc;
    // The stock gauge reports tenths of mAh. Map 50..150 mAh to 0..20%.
    return std::clamp((remaining_raw - 500) * 20 / 1000, 0, 20);
}

// Gauge indication only. The stock profile reports tenths of mA.
// Call only after successful reads. A negative current can be valid.
inline bool full(bool external, bool fc, int design_raw, int current_raw)
{
    return external && fc && design_raw == 7500 &&
           current_raw >= -10 && current_raw <= 10;
}
}  // namespace sticky_battery_display
