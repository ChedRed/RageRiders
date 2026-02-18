//
//   ____________________________________
//  |   _____           _____    _____   |
//  |  |  ___|   ___   |  ___|  |  ___|  |
//  |  | |___   | _ |  |___  |  |___  |  |
//  |  |_____|  |___|  |_____|  |_____|  |
//  |____________________________________|
//    Collection of SDL Simplifications:
//
//  -  A collection of tools designed to aid the developer in
//     utilizing the new SDL3 GPU API system with ease.
//     If any part of the API confuses me, then I simplify it here.
//
//  -  Copyright (c) 2025 Ryan Chou
//

#pragma once
#include <SDL3/SDL.h>
#include <cstdlib>
#include <string>


/** A struct with a 2D position and color.
*
* \param Position two floats defining the X and Y position.
*
* \param Color four floats defining the RGBA values.
*/
// typedef struct CoSS_Vertex CoSS_Vertex;
struct CoSS_Vertex{
    float position[2];
    float color[4];
};


/** A struct with a 2D position.
*
* \param Position two floats defining the X and Y position.
*/
// typedef struct CoSS_Point CoSS_Point;
struct CoSS_Point{
    float position[2];
};

/** A struct with an RGBA color.
*
* \param Position four floats defining the RGBA components of a color.
*/
// typedef struct CoSS_Color CoSS_Color;
struct CoSS_Color{
    float color[4];
};


/** A struct with a 4D position.
*
* \param Position four floats defining the X and Y position, as well as width and height.
*/
// typedef struct CoSS_Viewport CoSS_Viewport;
struct CoSS_Viewport{
    float position[4];
};


/** A struct designed to hold data.
*
* \param Data the data to transport.
*
* \param Size the size of the data.
*
* \param Offset the offset in memory that the data should be placed.
*/
// typedef struct CoSS_Packet CoSS_Packet;
struct CoSS_Packet{
    void * Data;
    Uint32 Size;
    Uint32 Offset;
};


/** A struct with info for CoSS_UploadGPU.
*
* \param BufferUsage a Uint32 defined by SDL_GPU_BUFFERUSAGE.
*
* \param Cycling wether or not to use cycling provided by SDL.
*/
// typedef struct CoSS_UploadGPUBufferInfo CoSS_UploadGPUBufferInfo;
struct CoSS_UploadGPUBufferInfo{
    SDL_GPUBufferUsageFlags BufferUsage;
    bool Cycling;
};
// struct CoSS_UpdateGPUBufferInfo{
//     SDL_GPUBuffer * Buffer;
//     CoSS_Packet * Packets;
// };


/** A struct with info for CoSS_UploadGPU.
*
* \param TextureInfo the info used by CoSS_UploadGPU.
*
* \param Cycling wether or not to use cycling provided by SDL.
*/
// typedef struct CoSS_UploadGPUTextureInfo CoSS_UploadGPUTextureInfo;
struct CoSS_UploadGPUTextureInfo{
    SDL_GPUTextureCreateInfo * TextureInfo;
    bool Cycling;
};


/** A struct with info for CoSS_CreateShader.
*
* \param ShaderFormat a Uint32 defined by SDL_GPU_SHADERFORMAT.
*
* \param ShaderStage an enum defined by SDL_GPU_SHADERSTAGE.
*
* \param ShaderEntrypoint an std::string that represents the entrypoint of the shader.
*/
// typedef struct CoSS_CreateShaderInfo CoSS_CreateShaderInfo;
struct CoSS_CreateShaderInfo{
    Uint32 UniformCount;
    SDL_GPUShaderFormat ShaderFormat;
    SDL_GPUShaderStage ShaderStage;
    std::string ShaderEntrypoint;
};


/** A struct with info for CoSS_CreatePipeline.
*
* \param ShaderFormat a Uint32 defined by SDL_GPU_SHADERFORMAT.
*
* \param ShaderStage an enum defined by SDL_GPU_SHADERSTAGE.
*/
// typedef struct CoSS_CreatePipelineInfo CoSS_CreatePipelineInfo;
struct CoSS_CreatePipelineInfo{
    SDL_GPUVertexBufferDescription * VertexBufferDescription;
    Uint32 VertexBufferSize;
    SDL_GPUVertexAttribute * VertexAttributes;
    Uint32 VertexAttributeSize;
    SDL_GPUShader * VertexShader;
    SDL_GPUShader * FragmentShader;
    SDL_GPUPrimitiveType PrimitiveType;
    SDL_GPUGraphicsPipelineTargetInfo PipelineTarget;
};


/* */
extern CoSS_UploadGPUBufferInfo CoSS_UploadGPUVertexCycling;
extern CoSS_UploadGPUBufferInfo CoSS_UploadGPUVertexNoCycle;
extern CoSS_UploadGPUBufferInfo CoSS_UploadGPUUniformCycling;
extern CoSS_UploadGPUBufferInfo CoSS_UploadGPUUniformNoCycle;


/** Uploads data to the GPU.
*
* \param Device the GPU device from SDL.
*
* \param Data the data to upload.
*
* \param Size the size of the data.
*
* \param Info the info used for CoSS_UploadGPU.
*
* \param Buffer the buffer to be modified.
*/
SDL_GPUBuffer * CoSS_UploadGPUBuffer(SDL_GPUDevice * Device, void * Data, Uint32 Size, CoSS_UploadGPUBufferInfo * BufferInfo, SDL_GPUBuffer * Buffer = nullptr);


/** Updates data on the GPU.
*
* \param Data the data to upload.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_UploadGPU.
*
* \param Buffer the buffer to be modified.
*/
bool CoSS_UpdateGPUBuffer(SDL_GPUDevice * Device, SDL_GPUBuffer * Buffer, CoSS_Packet * Packets);


/** Uploads data to the GPU.
*
* \param Data the data to upload.
*
* \param Size the size of the data.
*
* \param Device the GPU device from SDL.
*
* \param TextureInfo the texture to be modified.
*/
SDL_GPUTexture * CoSS_UploadGPUTexture(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUTextureInfo * TextureInfo, SDL_GPUTexture * Texture = nullptr);


/** Creates a shader for the GPU.
*
* \param Path the path to the shader file.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_CreateShader.
*/
SDL_GPUShader * CoSS_CreateShader(std::string Path, SDL_GPUDevice * Device, CoSS_CreateShaderInfo * CoSShaderInfo);


/** Creates a shader for the GPU.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_CreatePipeline.
*/
SDL_GPUGraphicsPipeline * CoSS_CreatePipeline(SDL_GPUDevice * Device, CoSS_CreatePipelineInfo * CoSSPipelineInfo);
