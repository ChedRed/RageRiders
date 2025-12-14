#pragma once

using Uint32 = unsigned int;

typedef struct {
    struct CoSS_Point * CollisionLayer;
    struct CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
} LevelInitializer;

class Level {
    public:
    Level();
    void Load(LevelInitializer * Init, struct SDL_GPUDevice * Device);
    void Render(struct SDL_GPUDevice * Device, struct SDL_GPUCommandBuffer * Command, struct SDL_GPURenderPass * RenderPass);
    void Stop();
    private:
    CoSS_Point * CollisionLayer;
    CoSS_Vertex * VisibleLayer;
    Uint32 CollisionLayerSize;
    Uint32 VisibleLayerSize;
    struct SDL_GPUBuffer * CollisionLayerBuffer;
    struct SDL_GPUBuffer * VisibleLayerBuffer;
    struct SDL_GPUBuffer * OffsetBuffer;
};
