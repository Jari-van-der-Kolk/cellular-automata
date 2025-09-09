//
// Created by Jari on 07/08/2025.
//

#ifndef TICK_H
#define TICK_H

enum TickType {

    DELAYED,
    MANUAL,
    ITERATIONS,
    LAST_VALUE
};

struct TickC final {
    inline static int tickCount = 0;
    inline static int entityCount = 0;
    Event<entt::entity ,TickType> switchedStepType;
    Timer timer;
};

#endif //TICK_H
