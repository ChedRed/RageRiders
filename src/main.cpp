#include <SDL3/SDL.h>
#include "DebugLogger.hpp"
#include "Defaults.hpp"
#include "level/Level.hpp"

bool loop = true;

SDL_Event e;
SDL_Window * Window;
SDL_GPUDevice * Device;

int main(int argc, char * argv[]){
    Logger Log = Logger();

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
    Window = SDL_CreateWindow("Pong", DefaultOptions.ScreenWidth, DefaultOptions.ScreenHeight, SDL_WINDOW_RESIZABLE);
    Log.ir(Window, "SDL3", (std::string)"Error: SDL failed to create a window!\n" + SDL_GetError(), -1);
    Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    Log.ir(Device, "SDL3", (std::string)"Error: SDL failed to create a GPU device!\n" + SDL_GetError(), -1);
    SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetWindowMinimumSize(Window, 800, 600);

    Log.i("SDL3", "Succesfully initialized SDL!");

    Level Map = Level();
    Map.Load();

    while (loop){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_EVENT_QUIT:
                    loop = false;
                    break;
            }
        }


        Map.Render();
    }



    return 0;
}
