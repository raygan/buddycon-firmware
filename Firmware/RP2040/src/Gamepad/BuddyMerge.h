#pragma once

#include "Gamepad/Gamepad.h"

// Threshold for stick big-buddy-wins handoff. int16_t range is -32768..32767; ~10% = 3277.
static constexpr int32_t BUDDY_STICK_DEADZONE = 3277;

// Merge two PadIn states:
//   little = first controller (primary player, slot 0)
//   big    = second controller (helper player, slot 1)
//
// Rules:
//   buttons:  OR — either player pressing counts
//   dpad:     big buddy wins when active, else little buddy (prevents left+right conflicts)
//   sticks:   big buddy wins when outside deadzone, else little buddy
//   triggers: max of both (no directional conflict)
//   analog[]: max of both
Gamepad::PadIn buddy_merge(const Gamepad::PadIn& little, const Gamepad::PadIn& big);
