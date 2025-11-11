#pragma once
#include "level/Level.hpp"

typedef struct {
    unsigned int ScreenWidth;
    unsigned int ScreenHeight;
} Options;

Options DefaultOptions = {800, 600};

CoSS_Point DefaultLevelCollision[] = {
    {0, 0},
    {10, 0},
    {0, 10},
    {10, 10}
};

CoSS_Vertex DefaultLevelVisible[] = {
    {-5, -5, 0.1, 0.1, 0.1, 1},
    {10, -5, 0.1, 0.1, 0.1, 1},
    {-5, 0, 0.1, 0.1, 0.1, 1},
    {10, 0, 0.1, 0.1, 0.1, 1},
    {-5, 0, 0.1, 0.1, 0.1, 0},
    {-5, 0, 0.1, 0.1, 0.1, 1},
    {-5, 10, 0.1, 0.1, 0.1, 1},
    {0, 0, 0.1, 0.1, 0.1, 1},
    {0, 10, 0.1, 0.1, 0.1, 1},
    {0, 0, 0.1, 0.1, 0.1, 0},
    {0, 0, 0.4, 0.4, 0.4, 1},
    {10, 0, 0.4, 0.4, 0.4, 1},
    {0, 10, 0.4, 0.4, 0.4, 1},
    {10, 10, 0.4, 0.4, 0.4, 1}
};
