#ifndef APPLICATION_H
#define APPLICATION_H

#include <iostream>
#include <utility>
#include <raylib/raylib.h>
#include <magique/magique.hpp>
#include <magique/ecs/Scripting.h>
#include "Misc/SpatialHashgrid.h"
#include "../thirdparty/imgui/imgui_internal.h"
#include "Misc/Event.h"

// Define a macro for debugging
#ifdef DEBUG
#define DEBUG_PRINT(msg) std::cout << "DEBUG: " << msg << std::endl

#define SET_WINDOW_STATE() do { \
    SetWindowState(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_MINIMIZED); \
    TraceLog(LOG_DEBUG, "Window state set to resizable and minimized (DEBUG mode)"); \
    } while(0)

#else
    #define SET_WINDOW_STATE() ((void)0)
    #define DEBUG_PRINT(msg) // Does nothing in release builds
#endif

using namespace std;
using namespace magique;

//config
//#define MAGIQUE_MAX_PLAYERS = 100


enum EntityType : uint16_t
{
    DEBUGGER,
    HEX,
    STRUCTURE,
    UNIT,
    STEPMANAGER,
    HOME_SCREEN,
    PAUSE_MENU,
    
    MOVABLE_CAMERA, // The camera is static and not attached to a scripted entity
};

enum class MapID : uint8_t
{
    MAIN_LEVEL
};

class Application final : public magique::Game{

#pragma region Settings
public:

    static constexpr int PixelSize = 20;

    static constexpr MapID Map = MapID::MAIN_LEVEL;

    inline static entt::entity debugger = entt::null;
    inline static entt::entity cameraEntity = entt::null;
    inline static entt::entity stepManager = entt::null;

    inline static Vector2 screenSpacePosition;
    inline static bool canCameraMove = true;

    #pragma endregion

public:


    Application() : Game("Application"){}
    ~Application() {}
    void onStartup(AssetLoader& loader) override;
    void onLoadingFinished() override;
    void updateGame(GameState gameState) override;
    void postTickUpdate(GameState gameState) override;
    void drawGame(GameState gameState, Camera2D& camera) override;
    void drawUI(GameState gameState) override;
    void onCloseEvent() override;

private:


};




#endif // APPLICATION_H
