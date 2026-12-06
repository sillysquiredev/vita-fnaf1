#pragma once

#include <nex.hpp>
#include "appdata.hpp"
#include "objects/office/tablet.hpp"

using namespace NEX::Prefabs;
using namespace NEX::Core;
using namespace NEX::GL;

#include "objects/office/call.hpp"
#include "objects/office/fan.hpp"
#include "objects/office/simulation.hpp"

namespace Game::States
{
    struct Office : public IState
    {
        VitaFNAF1Data& appdata;
        Office(StateManager&, uint8_t);

        double u_view_offset = 0.5;
        std::shared_ptr<Shader> s_office;
        std::shared_ptr<Audio> a_freddy_nose;
        std::shared_ptr<TextureArray> t_office;
        std::shared_ptr<RenderTexture> tr_office_view;

        Sprite spr_office, spr_office_view;

        Objects::Office::Call o_call;
        Objects::Office::Fan o_fan;
        Objects::Office::Tablet o_tablet;
        std::unique_ptr<Objects::Office::Simulation> o_simulation;

        virtual void draw(int w, int h) override;
        virtual void update(double dt) override;
        virtual void event(SDL_Event&) override;
    };
}; // namespace Game::States
