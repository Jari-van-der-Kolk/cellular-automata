//
// Created by Jari on 11/03/2025.
//

#ifndef COMPONENTS_H
#define COMPONENTS_H
#include <raylib/raylib.h>
#include "../misc/Event.h"
#include "../misc/Timer.h"
#include <vector>
#include <random>
#include <cstddef>

#pragma region Enums


enum CellTypes {
    OCCUPIED,
    SOLID,
    SAND,
    WATER,
    GRASS,
    LIFE,
};

enum StepType {

    DELAYED,
    MANUAL,
    ITERATIONS,
    LAST_VALUE
};

enum MoveDirection {
    NONE = 0,
    UP = 1,
    DOWN = 2,
    LEFT = 3,
    RIGHT = 4,
    LEFT_UP = 5,
    RIGHT_UP = 6,
    DOWN_RIGHT = 7,
    DOWN_LEFT = 8,
};



enum IndexMover {
    ADD = 0,
    DECREASE = 1,
};

#pragma endregion

#pragma region CellComponent

struct CellC final {

    CellTypes type;
    Color cellColor;
    MoveDirection MoveDir;
    Event<entt::entity> DefaultActions;
    Event<entt::entity> MoveActions;
};

#pragma region MovePresets

static inline std::vector<MoveDirection> LeftPreferredActions = {DOWN, DOWN_LEFT, DOWN_RIGHT, LEFT, RIGHT };
static inline std::vector<MoveDirection> RightPreferredActions = {DOWN, DOWN_RIGHT, DOWN_LEFT, RIGHT, LEFT };

using MovePresets = std::unordered_map<CellTypes, std::vector<MoveDirection>>;

static inline MovePresets MovementPresets = {
    { OCCUPIED,     { LEFT, RIGHT, NONE } },
    { SOLID,     { NONE } },
    { SAND,      { DOWN, DOWN_LEFT, DOWN_RIGHT } },
    { WATER,     { DOWN, DOWN_LEFT, DOWN_RIGHT, LEFT, RIGHT, NONE } },
    { GRASS,     { UP, DOWN, LEFT, RIGHT } },
    {LIFE, {}}
};

inline static int movePresetID = 0;

inline static std::unordered_map<MoveDirection, MoveDirection> BlockadeDirection = {
{DOWN_LEFT, LEFT},
{DOWN_RIGHT, RIGHT},
{LEFT_UP, LEFT},
{RIGHT_UP, RIGHT},
};

inline static std::unordered_map<CellTypes, std::vector<CellTypes>> SwitchConditions = {
      {SAND, {WATER}},
      {WATER, {}},
      {GRASS, {}}
};

inline static std::unordered_map<CellTypes, std::vector<MoveDirection>> SwitchDirections = {
    {SAND, {}},
    {WATER, {}},
    {GRASS, {}},
};


using DirectionPresets = std::pair<MoveDirection, std::string>;

inline static DirectionPresets MoveDirections[] = {
    {MoveDirection::NONE,       "NONE"},
    {MoveDirection::UP,         "UP"},
    {MoveDirection::DOWN,       "DOWN"},
    {MoveDirection::LEFT,       "LEFT"},
    {MoveDirection::RIGHT,      "RIGHT"},
    {MoveDirection::LEFT_UP,    "LEFT_UP"},
    {MoveDirection::RIGHT_UP,   "RIGHT_UP"},
    {MoveDirection::DOWN_RIGHT, "RIGHT_DOWN"},
    {MoveDirection::DOWN_LEFT,  "DOWN_LEFT"}
};


static MoveDirection GetMovePresetDirection() {
    return MoveDirections[movePresetID].first;
}

static std::string GetMovePresetName() {
    return MoveDirections[movePresetID].second;

}

#pragma endregion

#pragma region CellPresets

inline static int cellPresetID = 0;

inline static CellC cellPresets[] = {
    {SOLID, BLACK},
    {SAND, YELLOW},
    {WATER, BLUE},
    {GRASS, GREEN},
};
inline static CellC& GetPreset() {
    // Use reference:
    CellC& preset = cellPresets[cellPresetID];
    return preset;
}

#pragma endregion

#pragma endregion

#pragma region StepComponent

struct StepC final {
    inline static int stepCount = 0;
    inline static int entityCount = 0;
    Event<entt::entity ,StepType> switchedStepType;
    Timer timer;
};

#pragma endregion



#endif //COMPONENTS_H
