#pragma once

#include <nex.hpp>
#include "appdata.hpp"
#include "objects/menu/background.hpp"
#include "objects/menu/manager.hpp"

using namespace NEX::Core;
using namespace NEX::GL;

namespace Game::States
{
    struct Menu : public IState
    {
        VitaFNAF1Data& appdata;

        Menu(StateManager&);

        std::unique_ptr<MTSDF::Text> t_texts[3];
        std::shared_ptr<MTSDF::Font> f_consolas;
        std::shared_ptr<Audio> a_static2, a_darkness_music, a_blip3;

        Objects::Menu::Background o_background;
        Objects::Menu::Manager o_selector;

        bool updates_disabled = false;
        virtual void draw(int w, int h) override;
        virtual void update(double dt) override;
        virtual void event(SDL_Event&) override;
    };
}; // namespace Game::States
