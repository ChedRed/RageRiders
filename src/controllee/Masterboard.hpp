#pragma once

#include <nlohmann/json.hpp>

class Masterboard {
    public:
    Masterboard();
    void LoadControls(nlohmann::json Controlmap);
    // float PollInputs(std::string Controlname);
    private:
    // std::vector<std::pair<std::string, std::vector<std::string> > > Controls;
    // const bool * Keystates;
};
