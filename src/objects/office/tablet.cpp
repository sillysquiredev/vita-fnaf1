#include "objects/office/tablet.hpp"
#include "nex/gl/assets/texture.hpp"

using namespace Game::Objects::Office;

static SDL_FRect RECT_FLIP = {.x = -520.0 / 960, .y = -510.0 / 544, .w = 860.0 / 960, .h = 100.0 / 544};
static SDL_FRect RECT_HOVER = {.x = RECT_FLIP.x - RECT_FLIP.w / 20,
    .y = RECT_FLIP.y - RECT_FLIP.h / 5,
    .w = RECT_FLIP.w * 1.10f,
    .h = RECT_FLIP.h * 1.4f};
static SDL_FRect MAP_RECT = {.x = 306.0 / 960, .y = -510.0 / 544, .w = 600.0 / 960, .h = 600.0 / 544};
static SDL_FRect FULL_RECT = {.x = -1.0, .y = -1.0, .w = 2.0, .h = 2.0};

Tablet::Tablet(VitaFNAF1Data& appdata) : appdata(appdata)
{
    this->ta_tablet_flip = AssetManager::get<TextureArray>("t_tablet_flip");
    this->ta_map = AssetManager::get<TextureArray>("t_tablet_map");
    this->tx_flip = AssetManager::get<Texture>("t_camera_flip");
    this->spr_flip.refresh_from_rect(RECT_FLIP);
    this->spr_full.refresh_from_rect(FULL_RECT);
    this->spr_map.refresh_from_rect(MAP_RECT);
}

void Tablet::draw(void)
{
    Texture::default_shader->use();
    Texture::default_shader->set_uniform("u_texture", 0);

    this->tx_flip->activate(GL_TEXTURE0);
    this->spr_flip.draw(*Texture::default_shader);

    if (this->state == TABLET_STATE_MOVING_UP || this->state == TABLET_STATE_MOVING_DOWN)
    {
        this->ta_tablet_flip.get()->textures[this->spr_tablet_index]->activate(GL_TEXTURE0);
        this->spr_full.draw(*Texture::default_shader);
    }

    if (this->state == TABLET_STATE_UP)
    {
        this->ta_map.get()->textures[this->spr_map_index]->activate(GL_TEXTURE0);
        this->spr_map.draw(*Texture::default_shader);
    }
}

void Tablet::update(double dt)
{
    auto mouse = InputManager::get_mouse_data();
    if (mouse.is_in_normalized_rect(RECT_HOVER))
    {
        if (this->state == TABLET_STATE_DOWN || this->state == TABLET_STATE_UP)
            this->appdata.o_cursor.type = Objects::CursorType::CURSOR_HIGHLIGHT;
        else if (this->state == TABLET_STATE_MOVING_DOWN || this->state == TABLET_STATE_MOVING_UP)
            this->appdata.o_cursor.type = Objects::CursorType::CURSOR_WAIT;
    }

    if (mouse.is_in_normalized_rect(RECT_FLIP))
    {
        if (this->state == TABLET_STATE_DOWN)
            this->state = TABLET_STATE_MOVING_UP;
        else if (this->state == TABLET_STATE_UP)
            this->state = TABLET_STATE_MOVING_DOWN;
    }
    else
    {
        if (this->state == TABLET_STATE_UP_HIDDEN)
            this->state = TABLET_STATE_UP;
        if (this->state == TABLET_STATE_DOWN_HIDDEN)
            this->state = TABLET_STATE_DOWN;
    }

    if (this->state == TABLET_STATE_MOVING_UP || this->state == TABLET_STATE_MOVING_DOWN)
    {
        this->t_tablet_flip.update(dt);
        if (this->t_tablet_flip.has_ticked())
        {
            this->spr_tablet_index += (this->state == TABLET_STATE_MOVING_DOWN) ? -1 : 1;
            if (this->spr_tablet_index >= 11)
                this->state = TABLET_STATE_UP_HIDDEN;
            else if (this->spr_tablet_index < 0)
                this->state = TABLET_STATE_DOWN_HIDDEN;

            this->spr_tablet_index = std::clamp(this->spr_tablet_index, 0, 10);
            this->t_tablet_flip.value = 0;
        }
    }

    this->t_map_flick.update(dt);
    if (this->t_map_flick.has_ticked())
        this->spr_map_index = (this->spr_map_index + 1) % this->ta_map->textures.size();
}
