#include <cstdlib>
#include <nex.hpp>

#include "appdata.hpp"
#include "main.hpp"
#include "objects/cursor.hpp"

#include <SDL3/SDL_main.h>

#ifdef __psp2__
// PSVita newlib + Sony SDK heap sizes.
// TODO: Probably I don't actually need this much.
int _newlib_heap_size_user = 96 * 1024 * 1024;   // 96MB
unsigned int sceLibcHeapSize = 32 * 1024 * 1024; // 32MB
unsigned int sceLibcHeapExtendedAlloc = 0;       // Lets libc resize automatically on getting full.
#endif

using namespace NEX::Core;
using namespace NEX::GL;

struct AppState : public IAppState
{
    double timer = 0;
    StateManager states;
    Window window = Window({.title = "Five Nights at Freddy's", .w = 960, .h = 544});
};

bool main_loop(double time, void* userData)
{
    constexpr double timer_rate = 1.0 / 60;
    constexpr double delta_time_limit = 1.0 / 2;

    AppState* const status = static_cast<AppState*>(userData);
    if (time < delta_time_limit)
        status->timer += time;

    while (status->timer > timer_rate)
    {
        status->states.update(timer_rate);
        status->timer -= timer_rate;
    }

    status->states.draw(status->window.w, status->window.h);
    status->window.swap();

    static SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        InputManager::handle_event(event);

        switch (event.type)
        {
            case SDL_EVENT_WINDOW_RESIZED:
                status->window.w = event.window.data1;
                status->window.h = event.window.data2;
                status->states.send(event);
                break;

            case SDL_EVENT_QUIT:
                status->running = false;
                break;

            case SDL_EVENT_KEY_DOWN:
                switch (event.key.key)
                {
                    case SDLK_F11:
                        status->window.set_fullscreen(!status->window.fullscreen);
                        status->states.send(event);
                        break;

                    default:
                        status->states.send(event);
                        break;
                }
                break;

            default:
                status->states.send(event);
                break;
        }
    }

    // TODO: not really accurate and can cause problems, I should implement an
    // actual spin-locker or smth as the step rate might be off.
    SDL_DelayNS(SDL_SECONDS_TO_NS(timer_rate - status->timer));

    return true;
}

int main(int argc, char* argv[])
{
    UNUSED(argc);
    UNUSED(argv);

    NEX::Core::TrophyHandler::init();

    AppState status;
    status.window.use();
    status.window.vsync(true);

    static Texture tx_cursor = Texture(TextureConfig{
        .path = "assets/images/cursor.png",
    });
    status.states.set_userdata<VitaFNAF1Data>({.o_cursor = Game::Objects::Cursor(tx_cursor, 8, 3)});
    SDL_HideCursor();

    PUSH_STATE(status.states, Game::States::Main);
    RUN_MAIN_LOOP(main_loop, &status);

    return EXIT_SUCCESS;
}
