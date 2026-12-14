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
        std::shared_ptr<TextureArray> ta_tablet_flip, ta_map;
        int spr_tablet_index = 0, spr_map_index = 0;
        Timer t_tablet_flip = Timer(1.0 / 60), t_map_flick = Timer(1.0);

        std::shared_ptr<Texture> tx_flip;
        Sprite spr_flip, spr_full, spr_map;

        typedef enum
        {
            TABLET_STATE_DOWN = 0,
            TABLET_STATE_MOVING_UP,
            TABLET_STATE_UP,
            TABLET_STATE_UP_HIDDEN,
            TABLET_STATE_MOVING_DOWN,
            TABLET_STATE_DOWN_HIDDEN,
            TABLET_STATE_COUNT
        } table_state_t;
        table_state_t state = TABLET_STATE_DOWN;

        Tablet(VitaFNAF1Data&);

        void draw(void);
        void update(double);
    };
}; // namespace Game::Objects::Office
