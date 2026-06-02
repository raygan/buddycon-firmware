#include "Gamepad/BuddyMerge.h"

static inline bool stick_active(int16_t x, int16_t y) {
    int32_t ax = x < 0 ? -x : x;
    int32_t ay = y < 0 ? -y : y;
    return (ax > BUDDY_STICK_DEADZONE || ay > BUDDY_STICK_DEADZONE);
}

Gamepad::PadIn buddy_merge(const Gamepad::PadIn& little, const Gamepad::PadIn& big) {
    Gamepad::PadIn out;

    // Buttons: OR — either player pressing counts.
    out.buttons = little.buttons | big.buttons;

    // D-pad: big buddy wins when active, otherwise little buddy.
    // Avoids undefined simultaneous left+right or up+down conflicts.
    out.dpad = (big.dpad != Gamepad::DPAD_NONE) ? big.dpad : little.dpad;

    // Sticks: big buddy wins when outside deadzone, otherwise little buddy.
    if (stick_active(big.joystick_lx, big.joystick_ly)) {
        out.joystick_lx = big.joystick_lx;
        out.joystick_ly = big.joystick_ly;
    } else {
        out.joystick_lx = little.joystick_lx;
        out.joystick_ly = little.joystick_ly;
    }

    if (stick_active(big.joystick_rx, big.joystick_ry)) {
        out.joystick_rx = big.joystick_rx;
        out.joystick_ry = big.joystick_ry;
    } else {
        out.joystick_rx = little.joystick_rx;
        out.joystick_ry = little.joystick_ry;
    }

    // Triggers: max of both — no directional conflict possible.
    out.trigger_l = (big.trigger_l > little.trigger_l) ? big.trigger_l : little.trigger_l;
    out.trigger_r = (big.trigger_r > little.trigger_r) ? big.trigger_r : little.trigger_r;

    // Analog button pressures: max of both.
    for (int i = 0; i < 10; ++i)
        out.analog[i] = (big.analog[i] > little.analog[i]) ? big.analog[i] : little.analog[i];

    return out;
}
