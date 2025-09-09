//
// Created by Jari on 17/03/2025.
//

#include "Loader.h"

#include <../src/ecs/Components/Components.h>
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



    SetEntityScript(STEPMANAGER, new StepScript());
    RegisterEntity(STEPMANAGER,
                   [](entt::entity e, EntityType type)
                   {
                       SetIsEntityScripted(e, true);
                       GiveComponent<TickC>(e);

                   });
    SetEntityScript(HEX, new HexagonScript());
    RegisterEntity(HEX,
                  [](entt::entity e, EntityType type)
                  {
                      SetIsEntityScripted(e, true);
                      GiveComponent<Hex>(e);

                  });

}

/*RegisterEntity(CELL,
                  [](entt::entity e, EntityType type)
                  {
                      SetIsEntityScripted(e, true);
                      GiveComponent<CellC>(e);
                      GiveActor(e);
                  });
   RegisterEntity(UNIT,
                  [](entt::entity e, EntityType type)
                  {
                      SetIsEntityScripted(e, true);
                      GiveComponent<CellC>(e);
                      GiveActor(e);
                  });*/