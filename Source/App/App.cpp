/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "App.h"

#include <Audio/AudioPlayer.h>
#include <Debug/DebugAssetLoader.h>
#include <Gfx/AssetLoader.h>
#include <SDL3/SDL_init.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <UI/AssetLoader.h>
#include <UI/Window.h>
#include <Util/Log.h>
#include <Util/Random.h>
#include <Util/String.h>

App* App::s_app = nullptr;

ErrorOr<Ref<App>> App::post_settings_init(V2I window_size, bool is_windowed, String const& window_title, float seconds_per_frame, OwnedRef<Scene> scene)
{
    MemoryArena system_arena { "System"_s };

    // Init SDL
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
        return Error { myprintf("SDL could not be initialised! :(\n {0}"_s, { String::from_null_terminated(SDL_GetError()) }) };
    }

    SDL_Window* window = SDL_CreateWindow(window_title.raw_pointer_to_characters(), window_size.x, window_size.y, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (!window) {
        return Error { myprintf("Window could not be created! :(\n {0}"_s, { String::from_null_terminated(SDL_GetError()) }) };
    }

    SDL_SetWindowMinimumSize(window, 800, 600);
    if (!is_windowed) {
        SDL_SetWindowFullscreen(window, true);
    }

    // Init audio
    if (!MIX_Init()) {
        return Error { myprintf("SDL_mixer could not be initialised! :(\n {0}"_s, { String::from_null_terminated(SDL_GetError()) }) };
    }

    if (auto maybe_error = Audio::AudioPlayer::initialize(); maybe_error.is_error())
        return maybe_error.release_error();

    // Init input
    init_input_state(system_arena);

    // Init assets
    Assets::initAssets("Assets"_s);
    auto& assets = asset_manager();

    // Init renderer
    if (!Renderer::initialize(window))
        return Error { "Failed to initialize renderer!"_s };
    auto& renderer = the_renderer();

    // Register asset loaders and listeners
    assets.register_listener(renderer);
    if (Console::is_enabled())
        assets.register_listener(Console::the());
    assets.register_asset_loader(adopt_own(*new Gfx::AssetLoader));
    assets.register_asset_loader(adopt_own(*new UI::AssetLoader));
    assets.register_asset_loader(adopt_own(*new DebugAssetLoader));

    s_app = new App(move(system_arena), window, seconds_per_frame, move(scene));

    // Init UI
    // NB: Done after creating the App, because it stores a pointer to the system arena.
    UI::init(&s_app->system_arena());

    return { *s_app };
}

void App::destruct()
{
    // FIXME: This is a stop-gap measure until everything is fixed up.
    //        We shouldn't need to close the app manually before the Renderer, but we currently do.
    s_app = nullptr;
}

App& App::the()
{
    ASSERT(s_app != nullptr);
    return *s_app;
}

App::App(MemoryArena&& system_arena, SDL_Window* window, float seconds_per_frame, OwnedRef<Scene> scene)
    : m_system_arena(move(system_arena))
    , m_sdl_window(window)
    , m_delta_time(seconds_per_frame)
    , m_cosmetic_random(Random::create())
    , m_scene(move(scene))
{
    m_scene->on_enter();
}

App::~App()
{
    logInfo("Destructing app"_s);

    m_scene->on_exit();

    freeRenderer();
    MIX_Quit();
    SDL_DestroyWindow(m_sdl_window);
    SDL_Quit();
}

void App::switch_to_scene(OwnedRef<Scene> scene)
{
    m_next_scene = move(scene);
}

void App::transition_to_next_scene_if_needed()
{
    if (!m_next_scene)
        return;

    m_scene->on_exit();
    UI::closeAllWindows(); // FIXME: Should this go here? Or in Scene::on_leave() or something?
    m_scene = m_next_scene.release_nonnull();
    m_scene->on_enter();
}

Scene& App::scene() const
{
    return *m_scene;
}
