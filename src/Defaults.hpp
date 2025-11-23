#pragma once
#include "level/Level.hpp"

typedef struct {
    unsigned int ScreenWidth;
    unsigned int ScreenHeight;
} Options;

inline Options DefaultOptions = {800, 600};

inline CoSS_Point DefaultLevelCollision[] = {
    {0, 0},
    {10, 0},
    {0, 10},
    {10, 10}
};

inline CoSS_Vertex DefaultLevelVisible[] = {
    {-5, -5, 0.1, 0.1, 0.1, 1},
    {10, -5, 0.1, 0.1, 0.1, 1},
    {-5, 10, 0.1, 0.1, 0.1, 1},
    {10, 10, 0.1, 0.1, 0.1, 1},
    {10, 10, 0.1, 0.1, 0.1, 1}, // For skipping, double your last location and your next,
    {0, 0, 0.4, 0.4, 0.4, 1},
    {0, 0, 0.4, 0.4, 0.4, 1},
    {0, 10, 0.4, 0.4, 0.4, 1},
    {10, 0, 0.4, 0.4, 0.4, 1},
    {10, 10, 0.4, 0.4, 0.4, 1},
    {10, 10, 0.4, 0.4, 0.4, 1},
}; // Double the last point as well???
