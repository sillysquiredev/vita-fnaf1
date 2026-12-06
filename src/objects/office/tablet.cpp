#include "objects/office/tablet.hpp"
#include "nex/gl/assets/texture.hpp"

using namespace Game::Objects::Office;

static SDL_FRect RECT_FLIP = {.x = -500.0 / 960, .y = -510.0 / 544, .w = 960.0 / 960, .h = 110.0 / 544};

Tablet::Tablet(VitaFNAF1Data& appdata) : appdata(appdata)
{
    this->tx_flip = AssetManager::get<Texture>("t_camera_flip");
    this->spr_fan.refresh_from_rect(RECT_FLIP);
}

void Tablet::draw(void)
{
    Texture::default_shader->use();
    Texture::default_shader->set_uniform("u_texture", 0);
    this->tx_flip->activate(GL_TEXTURE0);
    this->spr_fan.draw(*Texture::default_shader);
}

void Tablet::update(double dt)
{ UNUSED(dt); }
