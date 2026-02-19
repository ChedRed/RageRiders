#include "../CoSS.hpp"
#include "Level.hpp"

#include "../DebugLogger.hpp"

Level::Level(){

    return;
}

void Level::Load(LevelInitializer * Init, SDL_GPUDevice * Device){
    Logger Log = Logger();
    CollisionLayer = Init->CollisionLayer;
    VisibleLayer = Init->VisibleLayer;
    // CollisionLayerBuffer = CoSS_UploadGPUBuffer(Device, CollisionLayer, Init->CollisionLayerSize, &CoSS_UploadGPUVertexCycling);
    CoSS_Vertex Offset[1] = {{0, 0, 0, 0, 0, 0}};
    OffsetBuffer = CoSS_UploadGPUBuffer(Device, Offset, sizeof(Offset), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    VisibleLayerBuffer = CoSS_UploadGPUBuffer(Device, VisibleLayer, Init->VisibleLayerSize, &CoSS_UploadGPUInfoGeneric.VertexCycling);

    Log.d("Level", "Printing VisibleLayer:");
    for (int i = 0; i < 11; i++){
        Log.d("Level", std::to_string(VisibleLayer[i].position[0]) + ", " + std::to_string(VisibleLayer[i].position[1]) + ", " + std::to_string(VisibleLayer[i].color[0]) + ", " + std::to_string(VisibleLayer[i].color[1]) + ", " + std::to_string(VisibleLayer[i].color[2]) + ", " + std::to_string(VisibleLayer[i].color[3]));
    }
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
