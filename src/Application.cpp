#include "Application.h"

#include <ecs/Components/Components.h>
#include <ecs/Scripts.h>

#include "ecs/Systems.h"
#include "Loading/Loader.h"
#include "entt/entt.hpp"
#include "raylib/raylib.h"
//TODO

//clicking on the map will result in spawning in the cell type you want
//you can quickly select new types of cellular automata with the numbers on the keyboard
//have at least 4 cell types like sand and water




void Application::onStartup(AssetLoader &loader) {
    SetTargetFPS(100);
    SET_WINDOW_STATE();
    loader.registerTask(new EntityLoader(), THREAD_ANY);
}

void Application::onLoadingFinished() {


    cameraEntity = CreateEntity(MOVABLE_CAMERA, 0, 0, Map);
    stepManager = CreateEntity(STEPMANAGER, 0, 0, Map);


    SystemHandlers::systemsUpdateHandler.subscribe([]{ SystemHandlers::SetMousePosition(screenSpacePosition); });
}

void Application::updateGame(GameState gameState) {

    SystemHandlers::systemsUpdateHandler.notify();
}

inline void Application::postTickUpdate(GameState gameState) {
    Game::postTickUpdate(gameState);
}

void Application::drawGame(GameState gameState, Camera2D& camera)
{
    BeginMode2D(camera);


    for (auto& e : GetDrawEntities())
    {
        auto& pos = GetComponent<PositionC>(e); // Get the implicit position component

        /*switch (pos.type)
        {
            case CELL:
            {


                break;
            }
            default:
                break;
        }*/
    }

    EndMode2D();
}

void Application::drawUI(GameState gameState) {

}


void Application::onCloseEvent() {
    Game::onCloseEvent();
}
