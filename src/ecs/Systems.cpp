//
// Created by Jari on 11/03/2025.
//
#include "Application.h"
#include "Systems.h"

#include "../Misc/SpatialHashgrid.h"



using namespace std;
//systems are reactions/inputs from the scripts which happen only upon player input




#pragma region StepSystem

#pragma endregion


#pragma region GridSystem

void GridSystem::CreateCells(int radius) {

    PositionC screenPosToWorld = FloorPositionToPixelSize(Application::screenSpacePosition);

    if (!IsGridHashOccupied(screenPosToWorld)) {

        const int size = Application::PixelSize;

        for (int x = 0; x < radius * size; x += size) {
            for (int y = 0; y < radius * size; y += size) {

                screenPosToWorld.x += x;
                screenPosToWorld.y += y;

                entt::entity newEntity = CreateEntity(CELL, screenPosToWorld.x, screenPosToWorld.y, MapID::MAIN_LEVEL);
                SetGridHash(newEntity, screenPosToWorld);
                cells++;
            }
        }
    }

}

std::pair<int, int> GridSystem::FloorVectorToPixelSize(const Vector2& position) {
    return {
        static_cast<int>(std::floor(position.x / Application::PixelSize) * Application::PixelSize),
        static_cast<int>(std::floor(position.y / Application::PixelSize) * Application::PixelSize)
    };
}

PositionC GridSystem::FloorPositionToPixelSize(const Vector2& position) {
    return {
        std::floor(position.x / Application::PixelSize) * Application::PixelSize,
        std::floor(position.y / Application::PixelSize) * Application::PixelSize
    };
}

GridCoord GridSystem::ToGridCoord(const PositionC& pos) {
    return {
        static_cast<int>(pos.x / Application::PixelSize),
        static_cast<int>(pos.y / Application::PixelSize)
    };
}

bool GridSystem::IsGridHashOccupied(const entt::entity self, const PositionC& pos) {
    auto entity = GetEntityAtGridHash(pos);
    return occupancyMap.contains(ToGridCoord(pos)) && self != entity;
}

bool GridSystem::IsGridHashOccupied(const PositionC &pos) {
    return occupancyMap.contains(ToGridCoord(pos));
}


entt::entity GridSystem::GetEntityAtGridHash(const PositionC& pos) {
    auto coord = ToGridCoord(pos);
    auto it = occupancyMap.find(coord);
    return (it != occupancyMap.end()) ? it->second : entt::null;
}

void GridSystem::SetGridHash(entt::entity self, const PositionC& pos) {
    occupancyMap[ToGridCoord(pos)] = self;
}

void GridSystem::RemoveGridHash(const PositionC& pos) {
    occupancyMap.erase(ToGridCoord(pos));
}

void GridSystem::MoveEntityHash(entt::entity self, MoveDirection dir) {
    auto& pos = GetComponent<PositionC>(self);
    RemoveGridHash(pos);
    pos = MovePosition(pos, dir);
    SetGridHash(self, pos);
}

void GridSystem::MoveEntityHash(entt::entity self, PositionC& newPos) {
    auto& pos = GetComponent<PositionC>(self);
    RemoveGridHash(pos);
    pos = newPos;
    SetGridHash(self, pos);
}


PositionC GridSystem::MovePosition(const PositionC& pos, const MoveDirection dir) {

    PositionC newPos = pos;

    switch (dir) {
        case UP:
            newPos.y -= Application::PixelSize;
            break;

        case DOWN:
            newPos.y += Application::PixelSize;
            break;

        case LEFT:
            newPos.x -= Application::PixelSize;
            break;

        case RIGHT:
            newPos.x += Application::PixelSize;
            break;

        case LEFT_UP:
            newPos.x -= Application::PixelSize;
            newPos.y -= Application::PixelSize;
            break;

        case RIGHT_UP:
            newPos.x += Application::PixelSize;
            newPos.y -= Application::PixelSize;
            break;

        case DOWN_RIGHT:
            newPos.x += Application::PixelSize;
            newPos.y += Application::PixelSize;
            break;

        case DOWN_LEFT:
            newPos.x -= Application::PixelSize;
            newPos.y += Application::PixelSize;
            break;
        default:
            break;
    }

    return newPos;
}

void GridSystem::Move(entt::entity self) {

    auto& cellC = GetComponent<CellC>(self);

    MoveDirection moveDir = GetUnoccupiedMoveDirection(self, cellC.type);
    MoveEntityHash(self, moveDir);
}

bool GridSystem::HasUnoccupiedMovePosition(entt::entity self, CellTypes cellType) {

    const PositionC& currentPos = GetComponent<PositionC>(self);
    PositionC nextPos = currentPos;

    for (auto moveDir : MovementPresets.find(cellType)->second) {
        nextPos = MovePosition(currentPos, moveDir);

        if (!IsGridHashOccupied(self, nextPos)) {
            return true;
        }
    }

    return false;
}

bool GridSystem::HasUnoccupiedMoveDirection(entt::entity self, MoveDirection moveDir) {
    const PositionC& currentPos = GetComponent<PositionC>(self);
    PositionC nextPos = MovePosition(currentPos, moveDir);

    if (IsGridHashOccupied(self, nextPos)) {
        return false;
    }

    return true;
}

PositionC GridSystem::GetUnoccupiedPosition(entt::entity self, CellTypes cellType){
    const PositionC& currentPos = GetComponent<PositionC>(self);

    for (auto moveDir : MovementPresets.find(cellType)->second) {
        PositionC nextPos = MovePosition(currentPos, moveDir);

        if (IsGridHashOccupied(self, nextPos)) {
            continue;
        }

        return nextPos;
    }

    return currentPos;
}

bool GridSystem::CheckBlockadeDirection(entt::entity self, PositionC other, MoveDirection moveDir) {
    if (BlockadeDirection.contains(moveDir)) {

        if (IsGridHashOccupied(self, other) || !HasUnoccupiedMoveDirection(self, BlockadeDirection.find(moveDir)->second)){
            return  true;
        }
        if (IsGridHashOccupied(self, other)) {
            return true;
        }
    }

    return false;
}

MoveDirection GridSystem::GetUnoccupiedMoveDirection(entt::entity self, CellTypes cellType) {
    const PositionC& currentPos = GetComponent<PositionC>(self);

    for (auto moveDir : MovementPresets.find(cellType)->second) {
        PositionC nextPos = MovePosition(currentPos, moveDir);

        if (CheckBlockadeDirection(self, nextPos, moveDir)) {
           continue;
        }
        if (SwitchConditionsCheck(self, nextPos)) {
            auto other = GetEntityAtGridHash(nextPos);
            Switch(self, other, moveDir);
            return NONE;
        }
        if (IsGridHashOccupied(self, nextPos)) {
            continue;
        }



        return moveDir;
    }



    return NONE;
}

bool GridSystem::SwitchConditionsCheck(entt::entity self, PositionC& nextPos) {

    auto& cellC = GetComponent<CellC>(self);
    const auto& otherEntity = GetEntityAtGridHash(nextPos);

    if (EntityHasComponents<CellC>(otherEntity)) {
        const auto& otherCellC = GetComponent<CellC>(otherEntity);

        for (auto t : SwitchConditions.find(cellC.type)->second) {
            if (t == otherCellC.type) {
                return true;
            }
        }
    }

    return false;
}

void GridSystem::Switch(entt::entity self, entt::entity other, MoveDirection cellType) {

    auto selfPos = GetComponent<PositionC>(self);
    auto otherPos = GetComponent<PositionC>(other);
    PositionC selfPosCopy = selfPos;
    PositionC otherPosCopy = otherPos;
    MoveEntityHash(other, selfPosCopy);
    MoveEntityHash(self, otherPosCopy);
}
#pragma endregion

