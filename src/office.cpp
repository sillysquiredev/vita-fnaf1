#include "office.hpp"
#include "nex/core/trophies.hpp"
#include "objects/office/tablet.hpp"

using namespace Game;

static SDL_FRect RECT_FREDDY_NOSE = SDL_FRect{.x = 500.0 / 960, .y = 165.0 / 544, .w = 30.0 / 960, .h = 30.0 / 544};

States::Office::Office(StateManager& sm, uint8_t night)
    : IState::IState(sm), appdata(sm.get_userdata<VitaFNAF1Data>()), o_call(Objects::Office::Call(appdata)),
      o_fan(Objects::Office::Fan(appdata)), o_tablet(Objects::Office::Tablet(appdata))
{
    sm.states.erase(sm.states.begin());

    this->t_office = AssetManager::get<TextureArray>("t_office");
    this->s_office = AssetManager::get<Shader>("s_office");

    this->a_freddy_nose = AssetManager::get<Audio>("a_freddy_nose");
    this->a_freddy_nose->set_gain_track(0.75);

    this->tr_office_view =
        std::make_shared<RenderTexture>(this->t_office->textures[0]->w, this->t_office->textures[0]->h);

    this->o_simulation = std::make_unique<Objects::Office::Simulation>(night);
}

void States::Office::draw(int w, int h)
{
    NEX::GL::clear_color(SDL_FColor{.r = 0.0f, .g = 0.0, .b = 0.0, .a = 1.0f});

    Texture::default_shader->use();
    Texture::default_shader->set_uniform("u_texture", 0);

    if (this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_UP &&
        this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_UP_HIDDEN)
    {
        this->tr_office_view->use();
        this->t_office->textures[0]->activate(GL_TEXTURE0);
        this->spr_office.draw(*Texture::default_shader);
        this->o_fan.draw();
        this->tr_office_view->unuse();
    }

    NEX::GL::set_view_letterbox({w, h}, {960, 544});

    if (this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_UP &&
        this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_UP_HIDDEN)  
    {
        this->s_office->use();
        this->s_office->set_uniform("u_texture", 0);
        this->s_office->set_uniform("u_view_offset", this->u_view_offset);
        this->tr_office_view->activate(GL_TEXTURE0);
        this->spr_office_view.draw(*this->s_office);
    }

    this->o_simulation->draw();
    this->o_call.draw();
    this->o_tablet.draw();

    Texture::default_shader->use();
    this->appdata.o_cursor.draw(*Texture::default_shader);
}

void States::Office::update(double dt)
{
    this->appdata.o_cursor.update();

    this->o_fan.update(dt);

    this->o_call.update(dt);
    this->o_tablet.update(dt);

    if (this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_DOWN)
        return;

    if (this->appdata.o_cursor.type != Objects::CursorType::CURSOR_NORMAL)
        return;

    auto m_data = InputManager::get_mouse_data().get_coords();
    if (m_data.x < 0.25)
    {
        u_view_offset -= 4 * dt * ((0.25 - m_data.x) / 0.25);
        if (u_view_offset <= 0)
            u_view_offset = 0;
        else
            this->appdata.o_cursor.type = Objects::CursorType::CURSOR_ARROW_LEFT;
    }
    else if (m_data.x > 0.75)
    {
        u_view_offset += 4 * dt * ((m_data.x - 0.75) / 0.25);
        if (u_view_offset >= 1)
            u_view_offset = 1;
        else
            this->appdata.o_cursor.type = Objects::CursorType::CURSOR_ARROW_RIGHT;
    }

    auto mouse = InputManager::get_mouse_data().get_coords();
    mouse.x += u_view_offset * (1210 - 960) / 960.0;
    if (SDL_PointInRectFloat(&mouse, &RECT_FREDDY_NOSE))
        this->appdata.o_cursor.type = Objects::CursorType::CURSOR_MASCOT;
}

void States::Office::event(SDL_Event& event)
{
    switch (event.type)
    {
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            if (this->o_tablet.state != Objects::Office::Tablet::TABLET_STATE_DOWN)
                break;

            auto mouse = InputManager::get_mouse_data().get_coords();
            mouse.x += u_view_offset * (1210 - 960) / 960.0;
            if (SDL_PointInRectFloat(&mouse, &RECT_FREDDY_NOSE))
            {
                this->a_freddy_nose->play_track();
                if (!NEX::Core::TrophyHandler::is_unlocked(Trophy::Honk))
                    NEX::Core::TrophyHandler::unlock(Trophy::Honk);
            }
            break;
        }
    }

    this->o_call.event(event);
}
