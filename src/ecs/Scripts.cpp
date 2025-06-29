//
// Created by Jari on 11/03/2025.
//

#include <iostream>
#include <Application.h>
#include "Scripts.h"
#include <algorithm>
#include <execution>
#include "Components.h"
#include "magique/internal/Macros.h"

using namespace std;

#pragma region Debugger

inline void DebuggerScript::onMouseEvent(entt::entity self) {
    if (IsKeyPressed(KEY_FIVE)) {
        cout << StepC::stepCount << endl;
    }
}

#pragma endregion

#pragma region InteractionBehaviour

void InteractorScript::onKeyEvent(entt::entity self) {

    if (IsKeyPressed(KEY_UP)) {

        MoveIndex(cellPresetID, ADD, 0, std::size(cellPresets));
        cout << cellPresetID << endl;
    }

    if (IsKeyPressed(KEY_DOWN)) {

        MoveIndex(cellPresetID, DECREASE, 0, std::size(cellPresets));
        cout << cellPresetID << endl;
    }

    if (IsKeyPressed(KEY_LEFT)) {
        MoveIndex(movePresetID, ADD, 0, std::size(MoveDirections));
        cout << GetMovePresetName() << endl;
    }

    if (IsKeyPressed(KEY_RIGHT)) {
        MoveIndex(movePresetID, DECREASE, 0, std::size(MoveDirections));
        cout << GetMovePresetName() << endl;
    }

    if(Application::canCameraMove) {

        auto& pos = GetComponent<PositionC>(self);
        if (IsKeyDown(KEY_W))
            pos.y -= 6;
        if (IsKeyDown(KEY_S))
            pos.y += 6;
        if (IsKeyDown(KEY_A))
            pos.x -= 6;
        if (IsKeyDown(KEY_D))
            pos.x += 6;
    }
    //  std::cout << pos.x << " " << pos.y << std::endl;
}

void InteractorScript::onMouseEvent(entt::entity self) {

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        StepC::entityCount+= 1;
        //cout << "entity count: " << StepC::entityCount << endl;
        GridSystem::CreateCells(1);
    }
}

#pragma endregion

#pragma region CellBehaviour

void CellBehaviour::onCreate(entt::entity self) {

    cout<< " created" << endl;
    auto& cellC = GetComponent<CellC>(self);
    const CellC& preset = GetPreset();

    cellC.type = preset.type;
    cellC.cellColor = preset.cellColor;
    cellC.MoveDir = NONE;

    //adds the functionality that needs to happen for the cell
    switch (cellC.type) {
        case SOLID:

            return;
        case SAND:
            cellC.MoveActions.subscribe(GridSystem::Move);

            break;
        case WATER:
            cellC.MoveActions.subscribe(GridSystem::Move);

            break;
        default:
            return;
    }

}

void CellBehaviour::onStep(entt::entity self) {
    auto& cellC = GetComponent<CellC>(self);

    cellC.DefaultActions.notify(self);

    cellC.MoveActions.notify(self);

}


#pragma endregion

#pragma region StepBehaviour

void StepScript::Evolution() {
    StepC::stepCount++;
    cout << "Step count: " << StepC::stepCount << endl;
    auto updateEntities = GetUpdateEntities();
    std::for_each(std::execution::par, updateEntities.begin(), updateEntities.end(), [](entt::entity e) {
        if (!GetIsEntityScripted(e)) {
            InvokeEvent<EventType::onStep>(e);
        }
    });
    /*for (const auto& a: updateEntities) {
        if (!GetIsEntityScripted(a)) {
            InvokeEvent<EventType::onStep>(a);
        }
    */
    }



void onSwitch(entt::entity self, StepType stepType) {
    StepC& stepC = GetComponent<StepC>(self);
    stepC.timer.stop();
    if (stepType == DELAYED) {
       stepC.timer.start(500, [&]{ StepScript::Evolution();});}
}

void StepScript::onCreate(entt::entity self) {
    // Subscribe to event
    StepC& stepC = GetComponent<StepC>(self);
    stepC.switchedStepType.subscribe(onSwitch);

}



void StepScript::onKeyEvent(entt::entity self) {
    auto& stepC = GetComponent<StepC>(self);

    if (IsKeyPressed(KEY_ONE)) {
        cout << " pressed" << endl;
        stepC.switchedStepType.notify(self, MANUAL);
    }
    if (IsKeyPressed(KEY_TWO)) {
        cout << " pressed" << endl;
        stepC.switchedStepType.notify(self, DELAYED);
    }
    if (IsKeyPressed(KEY_THREE)) {
        cout << " pressed" << endl;
        stepC.switchedStepType.notify(self, ITERATIONS);
    }


    //debug
    if (IsKeyPressed (KEY_SPACE)) {
        Evolution();

    }
}

#pragma endregion