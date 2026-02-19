#include "CoSS.hpp"
#include "DebugLogger.hpp"
#include "SDL3/SDL_gpu.h"
#include "level/Level.hpp"
#include "controller/Control.hpp"
#include <string>

bool loop = true;

SDL_Event e;
SDL_Window * Window;
SDL_GPUDevice * Device;

SDL_GPUTexture * Swapchain; // First swapchain texture
// SDL_GPUTexture * LastFrame; // Second swapchain texture
// SDL_GPUTextureCreateInfo LastFrameInfo; // Second swapchain texture info

CoSS_Point DefaultLevelCollision[4] = {
    {0, 0},
    {10, 0},
    {0, 10},
    {10, 10}
};

CoSS_Vertex DefaultLevelVisible[11] = {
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

typedef struct {
    unsigned int ScreenWidth;
    unsigned int ScreenHeight;
} Options;

inline Options DefaultOptions = {800, 600};

extern CoSS_Point DefaultLevelCollision[4];

extern CoSS_Vertex DefaultLevelVisible[11];

inline nlohmann::json DefaultKeybinds = nlohmann::json::parse(R"(
{
    "player": {
        "steer_left": ["left_joystick_left", "a"],
        "steer_right": ["left_joystick_right", "d"],
        "accelerate": ["right_joystick_up", "w"],
        "brake": ["right_joystick_down", "s"]
    }
}
)");


int main(int argc, char * argv[]){
    // Control Controls = Control();
    Options Opts = DefaultOptions;
    Logger Log = Logger();
    // Log.d("Fucker", std::to_string(sizeof(Control)));
    // Controls.LoadControls(DefaultKeybinds);


    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    Window = SDL_CreateWindow("Rage Riders - 1.0.0", Opts.ScreenWidth, Opts.ScreenHeight, SDL_WINDOW_RESIZABLE);
    Log.br(Window, "SDL3", (std::string)"Error: SDL failed to create a window!\n" + SDL_GetError(), -1);
    Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
    Log.br(Device, "SDL3", (std::string)"Error: SDL failed to create a GPU device!\n" + SDL_GetError(), -1);
    SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetWindowMinimumSize(Window, 800, 600);


    Log.i("SDL3", (std::string)"Succesfully initialized SDL with " + SDL_GetGPUDeviceDriver(Device));
    /// Begin copypaste clutter! TODO: Cleanup!
    // LastFrameInfo = {
    //     .type = SDL_GPU_TEXTURETYPE_2D,
    //     .format = SDL_GetGPUSwapchainTextureFormat(Device, Window),
    //     .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
    //     .width = Opts.ScreenWidth,
    //     .height = Opts.ScreenHeight,
    //     .layer_count_or_depth = 1,
    //     .num_levels = 1,
    //     .sample_count = SDL_GPU_SAMPLECOUNT_1,
    // };
    // LastFrame = SDL_CreateGPUTexture(Device, &LastFrameInfo);




    // Create shaders from filepaths
    Log.i("SDL3", SDL_GetBasePath());
    // CoSS_CreateShaderInfo VertDefaultShaderInfo = {.UniformCount=1, .ShaderFormat=SDL_GPU_SHADERFORMAT_METALLIB, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX, .ShaderEntrypoint="main0_vert"};
    // CoSS_CreateShaderInfo FragDefaultShaderInfo = {.UniformCount=0, .ShaderFormat=SDL_GPU_SHADERFORMAT_METALLIB, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT, .ShaderEntrypoint="main0_frag"};
    // SDL_GPUShader * VertDefaultShader = CoSS_CreateShader(((std::string)SDL_GetBasePath() + "shaders/default.metallib").c_str(), Device, &VertDefaultShaderInfo);
    // SDL_GPUShader * FragDefaultShader = CoSS_CreateShader(((std::string)SDL_GetBasePath() + "shaders/default.metallib").c_str(), Device, &FragDefaultShaderInfo);


    CoSS_CreateShaderInfo VertDefaultShaderInfo = {.UniformCount=1, .ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragDefaultShaderInfo = {.UniformCount=0, .ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertDefaultShader = CoSS_CreateShader(((std::string)SDL_GetBasePath() + "shaders/default.vert.spv").c_str(), Device, &VertDefaultShaderInfo);
    SDL_GPUShader * FragDefaultShader = CoSS_CreateShader(((std::string)SDL_GetBasePath() + "shaders/default.frag.spv").c_str(), Device, &FragDefaultShaderInfo);

    Log.br(SDL_GetError(), "SDL3", (std::string)"Error: SDL failed to read the shaders provided!\n" + SDL_GetError(), -1);
    Log.i("SDL3", "Successully accessed shader files");


    // Create render pipeline
    SDL_GPUColorTargetDescription ColorTargetDescription[1] = {{
        .format = SDL_GetGPUSwapchainTextureFormat(Device, Window),
        .blend_state = {
            .src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
            .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .color_blend_op = SDL_GPU_BLENDOP_ADD,
            .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
            .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
            .enable_blend = true,
        }}
    };
    SDL_GPUGraphicsPipelineTargetInfo PipelineTargetInfo = {.color_target_descriptions=ColorTargetDescription, .num_color_targets=1};

    SDL_GPUVertexAttribute DefaultAttributes[4];
    DefaultAttributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    DefaultAttributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    DefaultAttributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    DefaultAttributes[3] = {.location=3, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};


    SDL_GPUVertexBufferDescription DefaultPipelineVerticesBufferDescription[2];
    DefaultPipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    DefaultPipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=0};

    Log.d("SDL3", "Setup shader infos/descriptions");

    CoSS_CreatePipelineInfo DefaultPipelineInfo = {.VertexBufferDescription=DefaultPipelineVerticesBufferDescription, .VertexBufferSize=SDL_arraysize(DefaultPipelineVerticesBufferDescription), .VertexAttributes=DefaultAttributes, .VertexAttributeSize=SDL_arraysize(DefaultAttributes), .VertexShader=VertDefaultShader, .FragmentShader=FragDefaultShader, .PrimitiveType=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .PipelineTarget=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * DefaultPipeline = CoSS_CreatePipeline(Device, &DefaultPipelineInfo);

    Log.i("SDL3", "Successfully created graphics pipeline");

    SDL_ReleaseGPUShader(Device, VertDefaultShader);
    SDL_ReleaseGPUShader(Device, FragDefaultShader);

    Log.br(SDL_GetError(), "SDL3", (std::string)"Error: SDL failed to process the shaders provided!\n" + SDL_GetError(), -1);
    Log.i("SDL3", (std::string)"Successfuly processed shaders!");

    // Create sampler
    SDL_GPUSamplerCreateInfo SamplerInfo = {
        .min_filter = SDL_GPU_FILTER_NEAREST,
        .mag_filter = SDL_GPU_FILTER_NEAREST,
        .mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
        .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
        .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
    };
    SDL_GPUSampler * Sampler = SDL_CreateGPUSampler(Device, &SamplerInfo);
    Log.i("SDL3", (std::string)"Created GPU sampler for SDL3");
    /// Finish copypaste clutter
    Level Map = Level();
    LevelInitializer DefaultInit = {.CollisionLayer=DefaultLevelCollision, .VisibleLayer=DefaultLevelVisible, .CollisionLayerSize=sizeof(DefaultLevelCollision), .VisibleLayerSize=sizeof(DefaultLevelVisible)};
    Map.Load(&DefaultInit, Device);

    while (loop){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_EVENT_QUIT:
                    loop = false;
                    break;

                case SDL_EVENT_WINDOW_RESIZED:
                    int tWindoWidth, tWindowHeight;
                    SDL_GetWindowSize(Window, &tWindoWidth, &tWindowHeight); // Get window height
                    // LastFrameInfo.width = tWindoWidth;
                    // LastFrameInfo.height = tWindowHeight;

                    // SDL_ReleaseGPUTexture(Device, LastFrame); // Recreate secondary swapchain GPU texture
                    // LastFrame = SDL_CreateGPUTexture(Device, &LastFrameInfo);

                    Opts.ScreenWidth = tWindoWidth; // Set new screen size
                    Opts.ScreenHeight = tWindowHeight;
                    break;
            }
        }
        // Begin second copypaste clutter!
        SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
        SDL_WaitAndAcquireGPUSwapchainTexture(Command, Window, &Swapchain, &Opts.ScreenWidth, &Opts.ScreenHeight);
        SDL_GPUColorTargetInfo RenderTarget = {.texture=Swapchain, .clear_color={0.0f, 0.0f, 0.0f, 1.0f}, .load_op=SDL_GPU_LOADOP_CLEAR, .store_op=SDL_GPU_STOREOP_STORE, .cycle=true};
        SDL_GPURenderPass * RenderPass = SDL_BeginGPURenderPass(Command, &RenderTarget, 1, NULL);
        SDL_BindGPUGraphicsPipeline(RenderPass, DefaultPipeline);

        // Log.d("SDL3", "Printing Screen parameters:");
        // Log.d("SDL3", std::to_string(Opts.ScreenWidth) + ", " + std::to_string(Opts.ScreenHeight));
        float WidthFraction = (float)Opts.ScreenWidth/(float)32;
        float HeightFraction = (float)Opts.ScreenHeight/(float)18;
        float boolFraction = (WidthFraction>HeightFraction)?HeightFraction:WidthFraction;

        float Viewport[4] = {(float)Opts.ScreenWidth/boolFraction, (float)Opts.ScreenHeight/boolFraction, 1, 0};
        SDL_PushGPUVertexUniformData(Command, 0, &Viewport, sizeof(Viewport));
        Map.Render(Device, Command, RenderPass);

        // Push to screen
        SDL_EndGPURenderPass(RenderPass);
        SDL_SubmitGPUCommandBuffer(Command);

        // Copy current frame to previous frame texture
        // SDL_GPUCopyPass * CopyPass = SDL_BeginGPUCopyPass(Command);
        // SDL_GPUTextureLocation SwapchainLocation = {.texture=Swapchain, .mip_level=0, .layer=0, .x=0, .y=0, .z=0};
        // SDL_GPUTextureLocation LastFrameLocation = {.texture=LastFrame, .mip_level=0, .layer=0, .x=0, .y=0, .z=0};
        // SDL_CopyGPUTextureToTexture(CopyPass, &SwapchainLocation, &LastFrameLocation, Opts.ScreenWidth, Opts.ScreenHeight, 1, false);
        // SDL_EndGPUCopyPass(CopyPass);
        // Finish copypaste clutter

        Log.br(SDL_GetError(), "SDL3", (std::string)"Error: Catchall found an SDL error!\n" + SDL_GetError(), 1);
    }

    SDL_DestroyGPUDevice(Device);
    SDL_DestroyWindow(Window);
    SDL_Quit();

    return 0;
}
