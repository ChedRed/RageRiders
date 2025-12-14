#include "Masterboard.hpp"
#include "../CoSS.hpp"

Masterboard::Masterboard(){
    // Keystates = SDL_GetKeyboardState(NULL);
}

// void Masterboard::LoadControls(nlohmann::json Controlmap){
//     for (auto & Item : Controlmap["player"].items()){
//         std::pair<std::string, std::vector<std::string> > Map = {Item.key(), Item.value()};
//         Controls.push_back(Map);
//     }
// }

// float Masterboard::PollInputs(std::string Controlname){
//     return 0;
// }
