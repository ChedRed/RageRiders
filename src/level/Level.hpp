#pragma once
#include "../CoSS.hpp"
#include <vector>

typedef struct {
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
} LevelInitializer;

class Level{
    public:
    Level();
    void Load();
    void Render();
    void Stop();

};
