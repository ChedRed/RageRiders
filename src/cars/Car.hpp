#pragma once
#include "../CoSS.hpp"
#include "../DebugLogger.hpp"
#include "SDL3/SDL_gpu.h"

typedef struct {
    std::string CarName;
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
} CarInitializer;

class Car {
    public:
    Car();
    void Load(CarInitializer * Car, SDL_GPUDevice * Device);
    void Render(SDL_GPUDevice * Device, SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass);
    void Destroy();
    private:
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
    SDL_GPUBuffer * CollisionLayerBuffer;
    SDL_GPUBuffer * VisibleLayerBuffer;
    SDL_GPUBuffer * OffsetBuffer;
};
