//
// Created by Jari on 11/03/2025.
//

#ifndef SYSTEMS_H

#define SYSTEMS_H

#include <ankerl/unordered_dense.h>
#include "Application.h"
#include "Components/Components.h"
#include "../misc/Event.h"
#include "../misc/Timer.h"


struct SystemHandlers {

    inline static Event<>systemsUpdateHandler;

    static void SetMousePosition(Vector2& screenSpacePosition) {
        const PositionC& cameraPos = GetComponent<PositionC>(Application::cameraEntity);
        const Vector2 mousePos = {GetMousePosition().x, GetMousePosition().y};
        screenSpacePosition = {mousePos.x + cameraPos.x - GetScreenWidth() / 2, mousePos.y + cameraPos.y - GetScreenHeight() / 2};
        /*cout << " x: " << screenSpacePosition.x << " / y: " << screenSpacePosition.y << endl;*/
    }


};


struct GridSystem {


private:

public:
    static void CreateCells(int radius);
};

// Needed for use in unordered_set


static void MoveIndex(int& value, bool increase, int min, int max) {
    if (increase) {
        if (value >= max - 1)
            value = 0;
        else
            value++;
    }
    else {
        if (value <= min) {
            value = max - 1;
        }
        else {
            value--;
        }
    }
}


struct GridCoord {
    int x, y;

    bool operator==(const GridCoord& other) const {
        return x == other.x && y == other.y;
    }
};

namespace std {
    template <>
    struct hash<GridCoord> {
        std::size_t operator()(const GridCoord& coord) const {
            return std::hash<int>()(coord.x) ^ (std::hash<int>()(coord.y) << 1);
        }
    };
}


#endif //SYSTEMS_H
