#include "objects/menu/manager.hpp"
#include <SDL3/SDL_keycode.h>

#include "newspaper.hpp"
#include "nightloader.hpp"
#include "objects/cursor.hpp"

using namespace Game::Objects::Menu;

Manager::Manager(VitaFNAF1Data& appdata)
    : appdata(appdata), f_consolas(AssetManager::get<MTSDF::Font>("f_consolas")),
      f_consolas_bold(AssetManager::get<MTSDF::Font>("f_consolas_bold")),
      t_texts{
          MTSDF::Text(this->f_consolas, "New Game"),
          MTSDF::Text(this->f_consolas, "Continue"),
      },
      t_pointer(this->f_consolas, ">>"), t_night(this->f_consolas, "Night"),
      t_night_count(this->f_consolas_bold, "1") // TODO: this shouldn't be hard-coded
{
    // Load audio.
    this->a_blip3 = AssetManager::get<Audio>("a_blip3");

    // Set up the texts on screen.
    for (auto& text : this->t_texts)
    {
        text.pos.x = -700 / 960.0;
        text.size = 79 / 544.0;
        text.scale.x = 0.5;
    }
    this->t_texts[TEXT_NEW_GAME].pos.y = -70 / 544.0;
    this->t_texts[TEXT_CONTINUE].pos.y = -175 / 544.0;

    this->t_pointer.pos.x = -800 / 960.0;
    this->t_pointer.size = 79 / 544.0;
    this->t_pointer.scale.x = 0.5;

    this->t_night.pos.x = -680 / 960.0;
    this->t_night.pos.y = -240 / 544.0;
    this->t_night.size = 40 / 544.0;
    this->t_night.scale.x = 0.6;

    this->t_night_count.pos.x = -545 / 960.0;
    this->t_night_count.pos.y = -240 / 544.0;
    this->t_night_count.size = 40 / 544.0;
    this->t_night_count.scale.x = 0.6;
}

void Manager::update(void)
{
    // Mouse controls.
    auto mouse = InputManager::get_mouse_data().get_coords_normalized();
    for (size_t index = 0; index < TEXT_COUNT; index++)
    {
        const SDL_FRect text_box = this->t_texts[index].get_bounding_box();
        if (SDL_PointInRectFloat(&mouse, &text_box))
        {
            this->appdata.o_cursor.type = CursorType::CURSOR_HIGHLIGHT;
            set_index(index + 1);
            break;
        }
    }
}

void Manager::draw(void)
{
    if (this->current > 0)
    {
        this->t_pointer.pos.y = this->t_texts[this->current - 1].pos.y + 5.0 / 544;
        this->t_pointer.draw();
    }

    if (this->current == TEXT_CONTINUE + 1)
        this->t_night.draw(), this->t_night_count.draw();

    for (auto& text : this->t_texts) text.draw();
}

void Manager::event(SDL_Event& event, StateManager& sm)
{
    auto switch_night = [this, &sm]()
    {
        switch (this->current - 1)
        {
            case TEXT_NEW_GAME:
                PUSH_STATE(sm, Game::States::Newspaper);
                break;

            case TEXT_CONTINUE:
                PUSH_STATE(sm, Game::States::NightLoader, 1);
                // TODO: goto night[nightcount], not hard-coded
                break;
        }
    };

    const auto current = this->current - 1;
    auto& currentText = this->t_texts[current];

    switch (event.type)
    {
#if !defined(__psp2__)
        case SDL_EVENT_KEY_DOWN:
        {
            if (event.key.repeat)
                break;

            // Mouse position has priority.
            auto mousePosition = InputManager::get_mouse_data();
            if (this->current && mousePosition.is_in_normalized_rect(currentText.get_bounding_box()))
                break;

            // Keyboard input.
            switch (event.key.key)
            {
                case SDLK_UP:
                case SDLK_W:
                    if (this->current == 0)
                        set_index(TEXT_COUNT);
                    else
                        set_index((this->current == TEXT_NEW_GAME + 1) ? (size_t)TEXT_COUNT : current);
                    break;

                case SDLK_DOWN:
                case SDLK_S:
                    set_index((this->current == TEXT_COUNT) ? 1 : this->current + 1);
                    break;

                case SDLK_RETURN:
                case SDLK_SPACE:
                    switch_night();
                    break;
            }
            break;
        }
#endif
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            if (this->current == 0)
                break;

            if (InputManager::get_mouse_data().is_in_normalized_rect(currentText.get_bounding_box()))
                switch_night();
        }
            // TODO: gamepad input for Vita / PC.
    }
}

void Manager::set_index(size_t index)
{
    if (this->current != index)
        this->a_blip3->play_audio();
    this->current = index;
};
