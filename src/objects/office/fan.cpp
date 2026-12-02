#include "objects/office/fan.hpp"

using namespace Game::Objects::Office;

static SDL_FRect RECT_FAN = {.x = -24.0 / 960, .y = -210.0 / 544, .w = 163.0 / 960, .h = 300.0 / 544};

Fan::Fan(VitaFNAF1Data& appdata) : appdata(appdata)
{
    this->tx_fan = AssetManager::get<Texture>("tx_fan");
    this->spr_fan.refresh_from_rect(RECT_FAN);

    this->a_fan = AssetManager::get<Audio>("a_fan");
    this->a_fan->play_track();
    this->a_fan->set_gain_track(0.2);

    this->s_grid_texture = AssetManager::get<Shader>("s_grid_texture");
}

void Fan::draw(void)
{
    this->s_grid_texture->use();
    this->s_grid_texture->set_uniform("u_texture.id", 0);
    this->s_grid_texture->set_uniform("u_texture.index", (double)this->fan_image);
    this->s_grid_texture->set_uniform("u_texture.width", 1.0);
    this->s_grid_texture->set_uniform("u_texture.height", 3.0);
    this->tx_fan->activate(GL_TEXTURE0);
    this->spr_fan.draw(*this->s_grid_texture);
}

void Fan::update(double dt)
{
    if (!this->a_fan->is_playing_track())
        this->a_fan->play_track();

    this->ti_fan.update(dt);
    if (this->ti_fan.has_ticked())
        this->fan_image = (this->fan_image + 1) % 3;
}
