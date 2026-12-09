/*
 * Copyright (c) 2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <App/Forward.h>
#include <App/Scene.h>
#include <Debug/Console.h>
#include <Debug/Debug.h>
#include <IO/Paths.h>
#include <SDL3/SDL_video.h>
#include <Settings/Settings.h>
#include <Util/Log.h>
#include <Util/MemoryArena.h>
#include <Util/OwnedPtr.h>
#include <Util/String.h>

class App {
public:
    template<typename GameSettingsState>
    static ErrorOr<Ref<App>> initialize(String const& org_name, String const& app_name, String const& window_title, float seconds_per_frame, OwnedRef<Scene> scene, bool enable_debugging)
    {
        logInfo("Constructing app"_s);
        ASSERT(s_app == nullptr);

        // Init paths
        Paths::set_app_paths(org_name, app_name);

        // Init debug system
        if (enable_debugging) {
            debugInit();
            Console::init(globalDebugState->arena, 0.2f, 0.9f, 6.0f);
        }

        // Init settings
        // FIXME: We're relying on these two settings being defined, but that might not be true.
        //        A larger rework of SettingsState to remove the need for subclasses (replacing them with a
        //        lambda that registers the settings, that are all stored in the hashmap) is probably the
        //        best option, but I'll figure that out later.
        auto& settings = Settings::initialize<GameSettingsState>();
        auto resolution = settings.template get_typed_setting<V2I>("resolution"_s).value_or({ 1024, 600 });
        auto is_windowed = settings.template get_typed_setting<bool>("windowed"_s).value_or(true);

        // Everything else can be done outside of a template function, so let's do that.
        return post_settings_init(resolution, is_windowed, window_title, seconds_per_frame, move(scene));
    }

    // FIXME: Temporary measure!
    static void destruct();
    static App& the();
    ~App();

    float delta_time() const { return m_delta_time * m_speed_multiplier; }
    void set_delta_time(float delta_time) { m_delta_time = delta_time; }

    float speed_multiplier() const { return m_speed_multiplier; }
    void set_speed_multiplier(float multiplier) { m_speed_multiplier = multiplier; }

    MemoryArena& system_arena() { return m_system_arena; }
    Random& cosmetic_random() { return *m_cosmetic_random; }

    void switch_to_scene(OwnedRef<Scene>);
    void transition_to_next_scene_if_needed();
    Scene& scene() const;

private:
    static ErrorOr<Ref<App>> post_settings_init(V2I window_size, bool is_windowed, String const& window_title, float seconds_per_frame, OwnedRef<Scene> scene);

    App(MemoryArena&& system_arena, SDL_Window* window, float seconds_per_frame, OwnedRef<Scene>);

    static App* s_app;

    MemoryArena m_system_arena;

    SDL_Window* m_sdl_window;

    float m_delta_time { 0 };
    float m_speed_multiplier { 1 };

    OwnedRef<Random> m_cosmetic_random;
    OwnedRef<Scene> m_scene;
    OwnedPtr<Scene> m_next_scene { nullptr };
};
