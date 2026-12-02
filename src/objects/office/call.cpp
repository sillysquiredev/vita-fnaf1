#include "objects/office/call.hpp"
#include "appdata.hpp"
#include "objects/cursor.hpp"

using namespace Game::Objects::Office;

static SDL_FRect RECT_CALL = SDL_FRect{.x = -900.0 / 960, .y = 450.0 / 544, .w = 192.0 / 960, .h = 48.0 / 544};

Call::Call(VitaFNAF1Data& appdata) : appdata(appdata)
{
    this->a_call = AssetManager::get<Audio>("a_night_call");
    if (this->a_call)
        this->a_call->play_track();

    this->tx_mute_call = AssetManager::get<Texture>("t_mute_call");
    this->spr_mute_call.color.a = 0.66;
    this->spr_mute_call.refresh_from_rect(RECT_CALL);
}

void Call::draw(void)
{
    if (!this->a_call)
        return;

    if (t_call.ok && this->a_call->is_playing_track())
    {
        Texture::default_shader->use();
        Texture::default_shader->set_uniform("u_texture", 0);
        this->tx_mute_call->activate(GL_TEXTURE0);
        this->spr_mute_call.draw(*Texture::default_shader);
    }
}

void Call::update(double dt)
{
    if (!this->a_call)
        return;

    if (t_call.ok && this->a_call->is_playing_track())
    {
        auto mouse = InputManager::get_mouse_data().get_coords_normalized();
        if (SDL_PointInRectFloat(&mouse, &RECT_CALL))
            this->appdata.o_cursor.type = CURSOR_HIGHLIGHT;
    }

    if (!t_call.ok)
        this->t_call.update(dt);
}

void Call::event(SDL_Event& event)
{
    if (!this->a_call)
        return;

    switch (event.type)
    {
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            auto mouse = InputManager::get_mouse_data().get_coords_normalized();
            if (SDL_PointInRectFloat(&mouse, &RECT_CALL))
                this->a_call->stop_track();
            break;
        }
    }
}
