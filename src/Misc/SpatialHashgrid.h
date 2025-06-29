/// Created by Jari on 17/03/2025.

#ifndef SPATIALHASHGRID_H
#define SPATIALHASHGRID_H

#include <unordered_map>
#include <vector>
#include <utility>    // for std::pair
#include <cmath>      // for std::floor
#include <algorithm>  // for std::remove
#include <memory>     // for std::shared_ptr
#include <cassert>    // for assert
#include <raylib/raylib.h>
#include <magique/magique.hpp>

using namespace magique;

// Spatial Hash Grid class
class SpatialHashGrid {
public:
    float cellSize;

    // Ensure cellSize is positive and non-zero.
    explicit SpatialHashGrid(float size) : cellSize(size) {
        assert(size > 0 && "cellSize must be positive and non-zero.");
    }

    // Improved hash function for grid coordinates using a robust combination method.
    struct pair_hash {
        std::size_t operator()(const std::pair<int, int>& p) const {
            std::size_t h1 = std::hash<int>{}(p.first);
            std::size_t h2 = std::hash<int>{}(p.second);
            return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
        }
    };

    // Use shared_ptr for automatic memory management.
    // Note: If objects can move, you must remove and re-insert them to update their cell membership.
    std::unordered_map<std::pair<int, int>, std::vector<std::shared_ptr<PositionC>>, pair_hash> grid;

    // Get grid cell coordinates for a position.
    std::pair<int, int> GetCell(const Point& position) const {
        return { static_cast<int>(std::floor(position.x / cellSize)),
                 static_cast<int>(std::floor(position.y / cellSize)) };
    }

    // Insert an object into the grid.
    void Insert(const std::shared_ptr<PositionC>& obj) {
        auto cell = GetCell(obj->getPosition());
        grid[cell].push_back(obj);
    }

    // Remove an object from the grid.
    void Remove(const std::shared_ptr<PositionC>& obj) {
        auto cell = GetCell(obj->getPosition());
        auto it = grid.find(cell);
        if (it != grid.end()) {  // Only proceed if the cell exists.
            auto& cellObjects = it->second;
            cellObjects.erase(std::remove(cellObjects.begin(), cellObjects.end(), obj), cellObjects.end());
            if (cellObjects.empty()) {
                grid.erase(it);
            }
        }
    }

    // Query objects in nearby cells within a given range.
    std::vector<std::shared_ptr<PositionC>> Query(const Point& position, float range) const {
        std::vector<std::shared_ptr<PositionC>> nearbyObjects;
        auto cell = GetCell(position);

        int searchRadius = static_cast<int>(std::ceil(range / cellSize));

        // Check neighboring cells within the search radius.
        for (int dx = -searchRadius; dx <= searchRadius; ++dx) {
            for (int dy = -searchRadius; dy <= searchRadius; ++dy) {
                auto neighborCell = std::make_pair(cell.first + dx, cell.second + dy);
                auto it = grid.find(neighborCell);
                if (it != grid.end()) {
                    for (const auto& obj : it->second) {
                        if (obj->getPosition().euclidean(position) <= range) {
                            nearbyObjects.push_back(obj);
                        }
                    }
                }
            }
        }
        return nearbyObjects;
    }

    // Visualizes the spatial hash grid.
    // This method should be called within your drawing loop (i.e. between BeginDrawing() and EndDrawing()).
    void Visualize() const {
        for (const auto& cellPair : grid) {
            // Get the grid cell coordinates
            int cellX = cellPair.first.first;
            int cellY = cellPair.first.second;
            // Compute the world-space top-left corner of the cell.
            float x = cellX * cellSize;
            float y = cellY * cellSize;

            // Draw the cell boundary using Raylib's drawing function.
            // You can change the color (DARKGRAY) as needed.
            DrawRectangleLines(static_cast<int>(x), static_cast<int>(y),
                               static_cast<int>(cellSize), static_cast<int>(cellSize), DARKGRAY);

            // Optionally, draw the number of objects in the cell.
            std::string countStr = std::to_string(cellPair.second.size());
            DrawText(countStr.c_str(), static_cast<int>(x) + 2, static_cast<int>(y) + 2, 10, MAROON);

            // If desired, additional drawing using Magique functions can be added here.
            // For example, if Magique provides higher-level primitives or debugging overlays.
        }
    }
};

#endif // SPATIALHASHGRID_H


/*// Example usage in Magique
int main() {
    InitWindow(800, 600, "Spatial Hash Grid Example");
    SetTargetFPS(60);

    SpatialHashGrid hashGrid(50.0f);
    GameObject player = { 1, { 400, 300 } };
    hashGrid.insert(&player);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Example: Query nearby objects
        auto nearby = hashGrid.query(player.position, 100.0f);

        DrawCircleV(player.position, 10, BLUE);
        for (auto* obj : nearby) {
            DrawCircleV(obj->position, 10, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}*/


