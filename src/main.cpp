#include "main.hpp"

#include "assets/main.hpp"
#include "menu.hpp"

using namespace Game;

static SDL_FRect loader_rect = SDL_FRect{.x = 856.0 / 960, .y = -500.0 / 544, .w = 64.0 / 960, .h = 64.0 / 544};

States::Main::Main(StateManager& sm)
    : IState::IState(sm), f_tahoma(AssetManager::ensure_loaded<MTSDF::Font>(
                              "f_tahoma", "assets/images/fonts/tahoma.sdf.png", "assets/images/fonts/tahoma.csv")),
      t_warning{
          MTSDF::Text(f_tahoma, "WARNING!"),
          MTSDF::Text(f_tahoma, "This game contains flashing lights, loud"),
          MTSDF::Text(f_tahoma, "noises, and lots of jumpscares!"),
      }
{
    /// Fix text positions on the screen.
    for (auto& text : this->t_warning)
    {
        text.pos.x = 0;
        text.off.x = -0.5;
        text.size = 45 / 544.0;
        text.scale.x = 0.6;
    }
    this->t_warning[0].pos.y = 90 / 544.0;
    this->t_warning[1].pos.y = 0 / 544.0;
    this->t_warning[2].pos.y = -55 / 544.0;

    // Bottom right loader sprite.
    this->tx_loader = AssetManager::ensure_loaded<Texture>("t_loader",
        TextureConfig{
            .path = "assets/images/misc/spinner.png",
            .min_filter = GL_LINEAR,
            .mag_filter = GL_LINEAR,
        });
    this->spr_loader.refresh_from_rect(loader_rect);

    queue_assets(&this->loaded_count);
}

void States::Main::draw(int w, int h)
{
    NEX::GL::clear_color(SDL_FColor{.r = 0.0, .g = 0.0, .b = 0.0, .a = 1.0f});
    NEX::GL::set_view_letterbox({w, h}, {960, 544});

    // Draw loader if still loading.
    if (AssetManager::enqueued_count() != 0)
    {
        Texture::default_shader->use();
        Texture::default_shader->set_uniform("u_texture", 0);
        this->tx_loader->activate(GL_TEXTURE0);
        this->spr_loader.draw(*Texture::default_shader);
    }

    // Text fade out if not loading.
    for (auto& text : this->t_warning)
    {
        if (AssetManager::enqueued_count() == 0)
            text.color.a = (1.0 - this->ti_transition.progress()) * 255;
        else
            text.color.a = 255;

        text.draw(MTSDF::Font::default_shader);
    }

    Texture::default_shader->use();
}

void States::Main::update(double dt)
{
    if (AssetManager::enqueued_count() == 0)
    {
        this->ti_transition.update(dt);
        if (this->ti_transition.has_ticked())
            PUSH_STATE(this->state_manager, Game::States::Menu);
    }
    else
        AssetManager::process_enqueued();
}

void States::Main::event(SDL_Event& event)
{
    switch (event.type)
    {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            this->ti_transition.update(this->ti_transition.rate);
            break;
    }
}
