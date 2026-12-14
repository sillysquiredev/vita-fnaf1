#pragma once

#include <nex.hpp>

using namespace NEX::Prefabs;
using namespace NEX::Core;
using namespace NEX::GL;

inline void queue_assets(uint8_t* count, int night)
{
    // clang-format off
    AssetManager::remove("a_night_call"); // Unload previously loaded night call.

    static std::string call_paths[5] = {
        "assets/audio/night/calls/voiceover1c.mp3",
        "assets/audio/night/calls/voiceover2a.mp3",
        "assets/audio/night/calls/voiceover3.mp3",
        "assets/audio/night/calls/voiceover4.mp3", 
        "assets/audio/night/calls/voiceover5.mp3",
    };
    
    if (night >= 1 && night <= 5)
    {
        (*count)++;
        AssetManager::queue<Audio>("a_night_call", call_paths[night - 1], true);
    }

    (*count)++;
    AssetManager::queue<TextureArray>("t_office", std::vector<TextureConfig>{
        TextureConfig{.path = "assets/images/night/office/1.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/2.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/3.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/4.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/5.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
    });

    (*count)++;
    AssetManager::queue<Texture>("tx_usage",
        TextureConfig{.path = "assets/images/night/usage.png", .min_filter = GL_NEAREST, .mag_filter = GL_NEAREST}
    );

    (*count)++;
    AssetManager::queue<Shader>("s_night_usage",
        "assets/shaders/texture_default.vert", "assets/shaders/night/usage.frag"
    );

    (*count)++;
    AssetManager::queue<TextureArray>("t_door_right", std::vector<TextureConfig>{
        TextureConfig{.path = "assets/images/night/office/buttons/right/1-STOPPED.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/right/2-DOOR.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/right/3-LIGHT.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/right/4-BOTH.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR}
    });

    (*count)++;
    AssetManager::queue<TextureArray>("t_door_left", std::vector<TextureConfig>{
        TextureConfig{.path = "assets/images/night/office/buttons/left/1-STOPPED.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/left/2-DOOR.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/left/3-LIGHT.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/buttons/left/4-BOTH.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR}
    });

    (*count)++;
    AssetManager::queue<Texture>("tx_fan",
        TextureConfig{.path = "assets/images/night/fan.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR}
    );

    (*count)++;
    AssetManager::queue<Texture>("t_mute_call",
        TextureConfig{.path = "assets/images/night/mute.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR}
    );

    (*count)++;
    AssetManager::queue<Texture>("t_camera_flip",
        TextureConfig{.path = "assets/images/night/flip.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR}
    );

    (*count)++;
    AssetManager::queue<TextureArray>("t_tablet_flip", std::vector<TextureConfig>{
        TextureConfig{.path = "assets/images/night/office/tablet/01.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/02.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/03.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/04.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/05.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/06.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/07.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/08.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/09.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/10.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/office/tablet/11.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
    });

    (*count)++;
    AssetManager::queue<TextureArray>("t_tablet_map", std::vector<TextureConfig>{
        TextureConfig{.path = "assets/images/night/map/01.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
        TextureConfig{.path = "assets/images/night/map/02.png", .min_filter = GL_LINEAR, .mag_filter = GL_LINEAR},
    });

    (*count)++;
    AssetManager::queue<Shader>("s_office",
        "assets/shaders/office/background.vert", "assets/shaders/office/background.frag"
    );

    (*count)++;
    AssetManager::queue<Audio>("a_freddy_nose",
        "assets/audio/night/nose.mp3", true
    );

    (*count)++;
    AssetManager::queue<Audio>("a_fan",
        "assets/audio/night/fan.mp3", true
    );
    // clang-format on
}
