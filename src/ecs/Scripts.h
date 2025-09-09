//
// Created by Jari on 11/03/2025.
//

#ifndef SCRIPTS_H
#define SCRIPTS_H

#include <list>

#include "Systems.h"
#include <magique/ecs/Scripting.h>

/*
virtual void onCreate(entt::entity self) {}
virtual void onDestroy(entt::entity self) {}
virtual void onTick(entt::entity self, bool updated) {}
virtual void onStep(entt::entity self) {}
virtual void onKeyEvent(entt::entity self) {}
virtual void onMouseEvent(entt::entity self) {}
*/

using namespace magique;

/*
struct KeybindingPresets {
    inline static KeyboardKey[] = {
        KEY_A,
    };
};
*/

struct  StepScript final : EntityScript {

    void onCreate(entt::entity self) override;
    void onKeyEvent(entt::entity self) override;
    inline static void Evolution();

};

struct HexagonScript final : EntityScript {
    void onCreate(entt::entity self) override;
    void onKeyEvent(entt::entity self) override;

};


struct InteractorScript final :  EntityScript{

    inline static int counter = 0;
    inline static int radius = 1;
    void onKeyEvent(entt::entity self) override;
    void onMouseEvent(entt::entity self) override;
};

struct CellBehaviour final : EntityScript{

    inline static vector<pair<entt::entity, entt::entity>> collisionCells;


    void onCreate(entt::entity self) override;
    void onStep(entt::entity self) override;
};


#endif //SCRIPTS_H
