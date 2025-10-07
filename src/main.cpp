#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include "DebugLogger.h"

SDL_Event e;
bool loop = true;

int main(int argc, char * argv[]){
    Logger Log = Logger();

    SDL_Init(SDL_INIT_VIDEO);

    while (loop){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_EVENT_QUIT:
                    loop = false;
                    break;
            }
        }
    }



    return 0;
}
