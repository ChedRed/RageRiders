#include "CoSS.hpp"

#include <iostream>

// struct CoSS_Vertex{
//     float position[2];
//     float color[4];
// };

// struct CoSS_Point{
//     float position[2];
// };

// struct CoSS_Color{
//     float color[4];
// };

// struct CoSS_Viewport{
//     float position[4];
// };

// struct CoSS_Packet{
//     void * Data;
//     Uint32 Size;
//     Uint32 Offset;
// };

// struct CoSS_UploadGPUBufferInfo{
//     SDL_GPUBufferUsageFlags BufferUsage;
//     bool Cycling;
// };

// struct CoSS_UpdateGPUBufferInfo{
//     SDL_GPUBuffer * Buffer;
//     CoSS_Packet * Packets;
// };

// struct CoSS_UploadGPUTextureInfo{
//     SDL_GPUTextureCreateInfo * TextureInfo;
//     bool Cycling;
// };

// struct CoSS_CreateShaderInfo{
//     Uint32 UniformCount;
//     SDL_GPUShaderFormat ShaderFormat;
//     SDL_GPUShaderStage ShaderStage;
//     std::string ShaderEntrypoint;
// };

// struct CoSS_CreatePipelineInfo{
//     SDL_GPUVertexBufferDescription * VertexBufferDescription;
//     Uint32 VertexBufferSize;
//     SDL_GPUVertexAttribute * VertexAttributes;
//     Uint32 VertexAttributeSize;
//     SDL_GPUShader * VertexShader;
//     SDL_GPUShader * FragmentShader;
//     SDL_GPUPrimitiveType PrimitiveType;
//     SDL_GPUGraphicsPipelineTargetInfo PipelineTarget;
// };

CoSS_UploadGPUBufferInfo CoSS_UploadGPUVertexCycling = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
CoSS_UploadGPUBufferInfo CoSS_UploadGPUVertexNoCycle = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=false};
CoSS_UploadGPUBufferInfo CoSS_UploadGPUUniformCycling = {.BufferUsage=SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .Cycling=true};
CoSS_UploadGPUBufferInfo CoSS_UploadGPUUniformNoCycle = {.BufferUsage=SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .Cycling=false};

SDL_GPUBuffer * CoSS_UploadGPUBuffer(SDL_GPUDevice * Device, void * Data, Uint32 Size, CoSS_UploadGPUBufferInfo * BufferInfo, SDL_GPUBuffer * Buffer){

    // Create GPU buffer if necessary
    if (!Buffer){
        SDL_GPUBufferCreateInfo BufferCreateInfo = {.usage=BufferInfo->BufferUsage, .size=Size};
        Buffer = SDL_CreateGPUBuffer(Device, &BufferCreateInfo);
    }

    // Create GPU transfer buffer
    SDL_GPUTransferBufferCreateInfo TrBufferInfo = {.usage=SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size=Size};
    SDL_GPUTransferBuffer * TrBuffer = SDL_CreateGPUTransferBuffer(Device, &TrBufferInfo);

    // Map data to a space on the GPU
    void * Map = SDL_MapGPUTransferBuffer(Device, TrBuffer, BufferInfo->Cycling);
    memcpy(Map, Data, Size);
    SDL_UnmapGPUTransferBuffer(Device, TrBuffer);

    // Upload data from buffer to the GPU
    SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
    SDL_GPUCopyPass * Copy = SDL_BeginGPUCopyPass(Command);
    SDL_GPUBufferRegion BufferRegion = {Buffer, 0, Size};
    SDL_GPUTransferBufferLocation TrBufferLocation = {TrBuffer, 0};
    SDL_UploadToGPUBuffer(Copy, &TrBufferLocation, &BufferRegion, BufferInfo->Cycling);
    SDL_EndGPUCopyPass(Copy);
    SDL_SubmitGPUCommandBuffer(Command);
    SDL_ReleaseGPUTransferBuffer(Device, TrBuffer);
    return Buffer;
}


bool CoSS_UpdateGPUBuffer(SDL_GPUDevice * Device, SDL_GPUBuffer * Buffer, CoSS_Packet * Packets){
    return false;
}


SDL_GPUTexture * CoSS_UploadGPUTexture(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUTextureInfo * TextureInfo, SDL_GPUTexture * Texture){

    // Create GPU buffer if necessary
    if (!Texture){
        Texture = SDL_CreateGPUTexture(Device, TextureInfo->TextureInfo);
    }

    // Create GPU transfer buffer
    SDL_GPUTransferBufferCreateInfo TrBufferInfo = {.usage=SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size=Size};
    SDL_GPUTransferBuffer * TrBuffer = SDL_CreateGPUTransferBuffer(Device, &TrBufferInfo);

    // Map data to a space on the GPU
    void * Map = SDL_MapGPUTransferBuffer(Device, TrBuffer, TextureInfo->Cycling);
    memcpy(Map, Data, Size);
    SDL_UnmapGPUTransferBuffer(Device, TrBuffer);

    // Upload data from buffer to the GPU
    SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
    SDL_GPUCopyPass * Copy = SDL_BeginGPUCopyPass(Command);
    SDL_GPUTextureRegion BufferRegion = {.texture=Texture, .mip_level=0, .layer=0, .w=TextureInfo->TextureInfo->width, .h=TextureInfo->TextureInfo->height};
    SDL_GPUTextureTransferInfo TrBufferLocation = {.transfer_buffer=TrBuffer, .offset=0, .pixels_per_row=TextureInfo->TextureInfo->width, .rows_per_layer=TextureInfo->TextureInfo->height};
    SDL_UploadToGPUTexture(Copy, &TrBufferLocation, &BufferRegion, TextureInfo->Cycling);
    SDL_EndGPUCopyPass(Copy);
    SDL_SubmitGPUCommandBuffer(Command);
    SDL_ReleaseGPUTransferBuffer(Device, TrBuffer);
    return Texture;
}


SDL_GPUShader * CoSS_CreateShader(std::string Path, SDL_GPUDevice * Device, CoSS_CreateShaderInfo * CoSShaderInfo){
    size_t ShaderSize;
    void * ShaderData = SDL_LoadFile(Path.c_str(), &ShaderSize);
    SDL_GPUShaderCreateInfo ShaderInfo = {.code_size=ShaderSize, .code=(const Uint8 *)ShaderData, .entrypoint=CoSShaderInfo->ShaderEntrypoint.c_str(), .format=CoSShaderInfo->ShaderFormat, .stage=CoSShaderInfo->ShaderStage, .num_uniform_buffers=CoSShaderInfo->UniformCount};
    SDL_GPUShader * Shader = SDL_CreateGPUShader(Device, &ShaderInfo);
    SDL_free(ShaderData);
    return Shader;
}


SDL_GPUGraphicsPipeline * CoSS_CreatePipeline(SDL_GPUDevice * Device, CoSS_CreatePipelineInfo * CoSSPipelineInfo){

    SDL_GPUVertexInputState VertexInputState = {.vertex_buffer_descriptions=CoSSPipelineInfo->VertexBufferDescription, .num_vertex_buffers=CoSSPipelineInfo->VertexBufferSize, .vertex_attributes=CoSSPipelineInfo->VertexAttributes, .num_vertex_attributes=CoSSPipelineInfo->VertexAttributeSize};
    SDL_GPUGraphicsPipelineCreateInfo PipelineCreateInfo = {.vertex_shader=CoSSPipelineInfo->VertexShader, .fragment_shader=CoSSPipelineInfo->FragmentShader, .vertex_input_state=VertexInputState, .primitive_type=CoSSPipelineInfo->PrimitiveType, .target_info=CoSSPipelineInfo->PipelineTarget};
    return SDL_CreateGPUGraphicsPipeline(Device, &PipelineCreateInfo);
}
