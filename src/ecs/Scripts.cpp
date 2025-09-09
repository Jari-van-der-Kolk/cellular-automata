//
// Created by Jari on 11/03/2025.
//

#include <iostream>
#include <Application.h>
#include "Scripts.h"
#include <algorithm>
#include <execution>
#include "Components/Components.h"
#include "magique/internal/Macros.h"

using namespace std;

void StepScript::Evolution() {
    TickC::tickCount++;
    cout << "Step count: " << TickC::tickCount << endl;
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

void HexagonScript::onCreate(entt::entity self) {

}

void HexagonScript::onKeyEvent(entt::entity self) {

}


void StepScript::onKeyEvent(entt::entity self) {
    auto& stepC = GetComponent<TickC>(self);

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


void InteractorScript::onKeyEvent(entt::entity self) {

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

    }
}


void onSwitch(entt::entity self, TickType stepType) {
    TickC& stepC = GetComponent<TickC>(self);
    stepC.timer.stop();
    if (stepType == DELAYED) {
        stepC.timer.start(500, [&]{ StepScript::Evolution();});}
}

void StepScript::onCreate(entt::entity self) {
    // Subscribe to event
    TickC& stepC = GetComponent<TickC>(self);
    stepC.switchedStepType.subscribe(onSwitch);

}
