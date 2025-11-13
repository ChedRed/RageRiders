#include "Level.hpp"

Level::Level(){

    return;
}

void Level::Load(LevelInitializer * Init, SDL_GPUDevice * Device){
    CollisionLayer = Init->CollisionLayer;
    VisibleLayer = Init->VisibleLayer;
    // CollisionLayerBuffer = CoSS_UploadGPUBuffer(Device, CollisionLayer, Init->CollisionLayerSize, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    CoSS_Vertex Offset[1] = {{0, 0, 0, 0, 0, 0}};
    OffsetBuffer = CoSS_UploadGPUBuffer(Device, Offset, sizeof(Offset), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    VisibleLayerBuffer = CoSS_UploadGPUBuffer(Device, VisibleLayer, Init->VisibleLayerSize, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    return;
}

void Level::Render(SDL_GPUDevice * Device, SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass){
    SDL_GPUBufferBinding LayerBindings[2] = {{.buffer=VisibleLayerBuffer, .offset=0}, {.buffer=OffsetBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, LayerBindings, SDL_arraysize(LayerBindings));
    SDL_DrawGPUPrimitives(RenderPass, VisibleLayerSize, 1, 0, 0);
    return;
}

void Level::Stop(){

    return;
}
