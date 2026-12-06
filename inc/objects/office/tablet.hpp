#pragma once

#include <memory>
#include <nex.hpp>
#include "appdata.hpp"

using namespace NEX::Prefabs;
using namespace NEX::Core;
using namespace NEX::GL;

namespace Game::Objects::Office
{
    struct Tablet
    {
        VitaFNAF1Data& appdata;
        std::shared_ptr<Texture> tx_flip;
        Sprite spr_fan;

        Tablet(VitaFNAF1Data&);

        void draw(void);
        void update(double);
    };
}; // namespace Game::Objects::Office
