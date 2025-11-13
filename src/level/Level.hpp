#pragma once
#include "../CoSS.hpp"
#include <iostream>

typedef struct {
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
} LevelInitializer;

class Level{
    public:
    Level();
    void Load(LevelInitializer * Init, SDL_GPUDevice * Device);
    void Render(SDL_GPUDevice * Device, SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass);
    void Stop();
    private:
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
    SDL_GPUBuffer * CollisionLayerBuffer;
    SDL_GPUBuffer * VisibleLayerBuffer;
    SDL_GPUBuffer * OffsetBuffer;
};
