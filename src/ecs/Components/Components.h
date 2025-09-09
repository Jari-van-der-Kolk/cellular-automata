//
// Created by Jari on 11/03/2025.
//

#ifndef COMPONENTS_H
#define COMPONENTS_H
#include <raylib/raylib.h>
#include "../../Misc/Event.h"
#include "../../Misc/Timer.h"
#include "Hexagon.h"
#include "Tick.h"




enum IndexMover {
    ADD = 0,
    DECREASE = 1,
};

struct C_HexCoord { Hex hex; };
struct C_RenderHex { float size; Color fill; Color outline; };
struct C_WorldPos { Vector2 pos; }; // cached pixel center


// Tags
struct T_Hovered {};
struct T_Selected {};

#pragma endregion




#endif //COMPONENTS_H
