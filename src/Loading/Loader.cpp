//
// Created by Jari on 17/03/2025.
//

#include "Loader.h"

#include <ecs/Components.h>
#include <ecs/Scripts.h>
#include "raylib/raylib.h"
#include "../Application.h"

void EntityLoader::execute(AssetContainer &res) {

    CellBehaviour::collisionCells.reserve(1000);

    SetEntityScript(MOVABLE_CAMERA, new InteractorScript());
    RegisterEntity(MOVABLE_CAMERA,
                      [](entt::entity e, EntityType type)
                      {
                          SetIsEntityScripted(e, true);
                          GiveActor(e);
                          GiveCamera(e);
                      });

    SetEntityScript(CELL, new CellBehaviour());
    RegisterEntity(CELL,
                   [](entt::entity e, EntityType type)
                   {
                       SetIsEntityScripted(e, true);
                       GiveComponent<CellC>(e);
                       GiveActor(e);
                   });
    SetEntityScript(DEBUGGER, new DebuggerScript());
    RegisterEntity(DEBUGGER,
                   [](entt::entity e, EntityType type)
                   {
                       SetIsEntityScripted(e, true);
                   });
    SetEntityScript(STEPMANAGER, new StepScript());
    RegisterEntity(STEPMANAGER,
                   [](entt::entity e, EntityType type)
                   {
                       SetIsEntityScripted(e, true);
                       GiveComponent<StepC>(e);

                   });
}

