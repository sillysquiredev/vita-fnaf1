#pragma once

#include <memory>

#include <nex.hpp>
#include "appdata.hpp"

using namespace NEX::Core;
using namespace NEX::GL;

namespace Game::Objects::Menu
{
    enum Texts
    {
        TEXT_NEW_GAME = 0,
        TEXT_CONTINUE,
        TEXT_COUNT
    };

    struct Manager
    {
        VitaFNAF1Data& appdata;

        size_t current = 0;
        std::shared_ptr<MTSDF::Font> f_consolas, f_consolas_bold;
        MTSDF::Text t_texts[2], t_pointer, t_night, t_night_count;

        std::shared_ptr<Audio> a_blip3;

        Manager(VitaFNAF1Data&);
        void draw(void);
        void update(void);
        void event(SDL_Event&, StateManager&);

      private:
        void set_index(size_t);
    };
}; // namespace Game::Objects::Menu
