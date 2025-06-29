//
// Created by Jari on 11/03/2025.
//

#ifndef SYSTEMS_H

#define SYSTEMS_H

#include <ankerl/unordered_dense.h>
#include "Application.h"
#include "Components.h"
#include "../misc/Event.h"
#include "../misc/Timer.h"


struct SystemHandlers {

    inline static Event<>systemsHandler;
    static void SetMousePosition(Vector2& screenSpacePosition) {
        const PositionC& cameraPos = GetComponent<PositionC>(Application::cameraEntity);
        const Vector2 mousePos = {GetMousePosition().x, GetMousePosition().y};
        screenSpacePosition = {mousePos.x + cameraPos.x - GetScreenWidth() / 2, mousePos.y + cameraPos.y - GetScreenHeight() / 2};
        /*cout << " x: " << screenSpacePosition.x << " / y: " << screenSpacePosition.y << endl;*/
    }


};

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

struct GridSystem {


private:
    static GridCoord ToGridCoord(const PositionC& pos);
    static entt::entity GetEntityAtGridHash(const PositionC& pos);

    static void SetGridHash(entt::entity self, const PositionC& pos);
    static void RemoveGridHash(const PositionC& pos);

    static void MoveEntityHash(entt::entity self, MoveDirection dir);
    static void MoveEntityHash(entt::entity self, PositionC& newPos);

    static PositionC MovePosition(const PositionC& newPos, MoveDirection dir);


    static bool IsGridHashOccupied(entt::entity self, const PositionC& pos);
    static bool IsGridHashOccupied(const PositionC& pos);

    static bool HasUnoccupiedMovePosition(entt::entity self, CellTypes cellType);
    static bool HasUnoccupiedMoveDirection(entt::entity self, MoveDirection moveDir);
    static PositionC GetUnoccupiedPosition(entt::entity self, CellTypes cellType);
    static MoveDirection GetUnoccupiedMoveDirection(entt::entity self, CellTypes cellType);

    static bool CheckBlockadeDirection(entt::entity self, PositionC other, MoveDirection modeDir);

    static bool SwitchConditionsCheck(entt::entity self, PositionC& nextPos);
    static void Switch(entt::entity self, entt::entity other, MoveDirection cellType);

public:
    inline static int cells = 0;

    static inline ankerl::unordered_dense::map<GridCoord, entt::entity, std::hash<GridCoord>> occupancyMap;

    static void CreateCells(int radius);
    static std::pair<int, int> FloorVectorToPixelSize(const Vector2& position);
    static PositionC FloorPositionToPixelSize(const Vector2& position);

    static void Move(entt::entity self) ;
};

// Needed for use in unordered_set


static void MoveIndex(int& value, IndexMover m, int min, int max) {
    switch (m) {
        case ADD:
            if (value >= max - 1)
                value = 0;
            else
                value++;
            break;

        case DECREASE:
            if (value <= min) {
                value = max - 1;
            }
            else {
                value--;
            }

            break;
    }
}


static void ResetCollisionLayer(entt::entity self) {
    GetComponent<CollisionC>(self).unsetAll();
    GetComponent<CollisionC>(self).setLayer(DEFAULT_LAYER, true);
}

/*
struct GridSystem {
    inline static int cells = 0;
    static constexpr int PixelSize = 20;

    // Map grid coordinates to entities
    static inline ankerl::unordered_dense::map<GridCoord, entt::entity, std::hash<GridCoord>> occupancyMap;

    static void CreateCells(int radius) {
        auto screenPosToWorld = FloorVectorToPixelSize(Application::screenSpacePosition);
        const int size = PixelSize;

        for (int x = 0; x < radius * size; x += size) {
            for (int y = 0; y < radius * size; y += size) {
                entt::entity newEntity = CreateEntity(CELL, screenPosToWorld.first + x, screenPosToWorld.second + y, MapID::MAIN_LEVEL);

                PositionC pos {
                    static_cast<float>(screenPosToWorld.first + x),
                    static_cast<float>(screenPosToWorld.second + y)
                };

                SetOccupied(pos, newEntity);
                cells++;
            }
        }
    }

    static std::pair<int, int> FloorVectorToPixelSize(const Vector2& position) {
        return {
            static_cast<int>(std::floor(position.x / PixelSize) * PixelSize),
            static_cast<int>(std::floor(position.y / PixelSize) * PixelSize)
        };
    }

    static GridCoord ToCoord(const PositionC& pos) {
        return {
            static_cast<int>(pos.x / PixelSize),
            static_cast<int>(pos.y / PixelSize)
        };
    }

    static bool IsOccupied(const PositionC& pos) {
        return occupancyMap.contains(ToCoord(pos));
    }

    static entt::entity GetEntityAt(const PositionC& pos) {
        auto coord = ToCoord(pos);
        auto it = occupancyMap.find(coord);
        return (it != occupancyMap.end()) ? it->second : entt::null;
    }

    static void SetOccupied(const PositionC& pos, entt::entity entity) {
        occupancyMap[ToCoord(pos)] = entity;
    }

    static void SetUnoccupied(const PositionC& pos) {
        occupancyMap.erase(ToCoord(pos));
    }

    static void MoveEntity(const PositionC& oldPos, const PositionC& newPos, entt::entity entity) {
        SetUnoccupied(oldPos);
        SetOccupied(newPos, entity);
    }
};
*/


#endif //SYSTEMS_H
