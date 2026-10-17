#pragma once

#include <memory>
#include <nex.hpp>
#include "appdata.hpp"

using namespace NEX::Prefabs;
using namespace NEX::Core;
using namespace NEX::GL;

namespace Game::Objects::Office
{
    struct Fan
    {
        VitaFNAF1Data& appdata;
        std::shared_ptr<Audio> a_fan;
        std::shared_ptr<Texture> tx_fan;
        std::shared_ptr<Shader> s_grid_texture;
        Sprite spr_fan;

        Timer ti_fan = Timer(1.0 / 60);
        int fan_image = 0;

        Fan(VitaFNAF1Data&);

        void draw(void);
        void update(double);
    };
}; // namespace Game::Objects::Office
