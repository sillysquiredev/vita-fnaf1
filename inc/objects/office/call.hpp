#pragma once

#include <memory>
#include <nex.hpp>
#include "appdata.hpp"

using namespace NEX::Prefabs;
using namespace NEX::Core;
using namespace NEX::GL;

namespace Game::Objects::Office
{
    struct Call
    {
        VitaFNAF1Data& appdata;
        std::shared_ptr<Audio> a_call;
        std::shared_ptr<Texture> tx_mute_call;
        Sprite spr_mute_call;

        Timer t_call = Timer(16);

        Call(VitaFNAF1Data&);

        void draw(void);
        void update(double);
        void event(SDL_Event&);
    };
}; // namespace Game::Objects::Office
