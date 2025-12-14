#pragma once
#include "level/Level.hpp"
#include <nlohmann/json.hpp>

typedef struct {
    unsigned int ScreenWidth;
    unsigned int ScreenHeight;
} Options;

inline Options DefaultOptions = {800, 600};

extern CoSS_Point DefaultLevelCollision[4];

extern CoSS_Vertex DefaultLevelVisible[11];

inline nlohmann::json DefaultKeybinds = nlohmann::json::parse(R"(
{
    "player": {
        "left": ["left_joystick_left", "a"],
        "right": ["right_joystick_right", "d"],
        "up": ["up_joystick_up", "w"],
        "down": ["down_joystick_down", "s"]
    }
}
)");
