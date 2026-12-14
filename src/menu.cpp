#include "menu.hpp"

#include "appdata.hpp"
#include "nex/gl/assets/texture.hpp"

using namespace Game;

#define VERSION "v. 1.00 "

#ifdef __unix__
#define PLATFORM "UNIX"
#elif __psp2__
#define PLATFORM "VITA"
#elif EMSCRIPTEN
#define PLATFORM "WEB"
#elif _WIN32
#define PLATFORM "WINDOWS"
#else
#define PLATFORM "GENERIC"
#endif

States::Menu::Menu(StateManager& sm)
    : IState::IState(sm), appdata(sm.get_userdata<VitaFNAF1Data>()),
      f_consolas(AssetManager::get<MTSDF::Font>("f_consolas")),
      t_texts{MTSDF::Text(this->f_consolas, "Five\nNights\nat\nFreddy's"),
          MTSDF::Text(this->f_consolas, VERSION PLATFORM),
          MTSDF::Text(this->f_consolas, (char*)u8"\u00A92014 Scott Cawthon")},
      o_selector(appdata)
{
    sm.states.erase(sm.states.begin());

    this->a_static2 = AssetManager::get<Audio>("a_static2");
    this->a_darkness_music = AssetManager::get<Audio>("a_darkness_music");
    this->a_blip3 = AssetManager::get<Audio>("a_blip3");

    this->t_texts[0].pos.x = -700 / 960.0;
    this->t_texts[0].pos.y = 420 / 544.0;
    this->t_texts[0].size = 79 / 544.0;
    this->t_texts[0].scale.x = 0.5;

    this->t_texts[1].pos.x = -945 / 960.0;
    this->t_texts[1].pos.y = -1;
    this->t_texts[1].size = 40 / 544.0;
    this->t_texts[1].scale.x = 0.6;
    this->t_texts[1].off.y = 1;

    this->t_texts[2].pos.x = 945 / 960.0;
    this->t_texts[2].pos.y = -1;
    this->t_texts[2].size = 40 / 544.0;
    this->t_texts[2].scale.x = 0.6;
    this->t_texts[2].off.x = -1;
    this->t_texts[2].off.y = 1;

    this->a_darkness_music->play_track();
    this->a_static2->play_track();
    this->a_blip3->play_track();
}

void States::Menu::draw(int w, int h)
{
    NEX::GL::clear_color(SDL_FColor{.r = 0.0f, .g = 0.0, .b = 0.0, .a = 1.0f});
    NEX::GL::set_view_letterbox({w, h}, {960, 544});

    this->o_background.draw();
    this->o_selector.draw();
    for (auto& text : this->t_texts) text.draw();

    if (!this->updates_disabled)
        this->appdata.o_cursor.draw(*Texture::default_shader);
}

void States::Menu::update(double dt)
{
    if (this->updates_disabled)
    {
        AudioManager::stop_all_tracks();
        return;
    }

    this->appdata.o_cursor.update();

    if (!this->a_darkness_music->is_playing_track())
        this->a_darkness_music->play_track();

    this->o_background.update(dt);
    this->o_selector.update();
}

void States::Menu::event(SDL_Event& event)
{
    if (updates_disabled)
        return;
    this->o_selector.event(event, this->state_manager);
}
