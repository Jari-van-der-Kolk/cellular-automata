//
// Created by Jari on 11/03/2025.
//
#include "Application.h"
#include "Systems.h"

#include "../Misc/SpatialHashgrid.h"



using namespace std;
//systems are reactions/inputs from the scripts which happen only upon player input

static void sys_update_worldpos(entt::registry& r) {
    auto view = r.view<C_HexCoord, C_RenderHex>(entt::exclude<C_WorldPos>);
    for (auto e : view) {
        auto& hc = view.get<C_HexCoord>(e);
        auto& rd = view.get<C_RenderHex>(e);
        r.emplace<PositionC>(e, C_WorldPos{ hex_to_pixel(hc.hex, rd.size) });
    }


    auto dirty = r.view<C_HexCoord, C_RenderHex, PositionC>();
    for (auto e : dirty) {
        auto& hc = dirty.get<C_HexCoord>(e);
        auto& rd = dirty.get<C_RenderHex>(e);
        auto p = hex_to_pixel(hc.hex, rd.size);
        dirty.get<PositionC>(e).x = p.x;
        dirty.get<PositionC>(e).y = p.y;
    }
}


static void sys_render(entt::registry& r, const Camera2D& cam) {
    BeginMode2D(cam);


    // Base hexes
    auto base = r.view<C_WorldPos, C_RenderHex>(entt::exclude<T_Hovered, T_Selected>);
    for (auto e : base) {
        const auto& wp = base.get<C_WorldPos>(e);
        const auto& rd = base.get<C_RenderHex>(e);
        draw_hex_filled(wp.pos, rd.size, rd.fill, rd.outline);
    }


    // Hovered on top
    auto hovered = r.view<C_WorldPos, C_RenderHex, T_Hovered>();
    for (auto e : hovered) {
        const auto& wp = hovered.get<C_WorldPos>(e);
        const auto& rd = hovered.get<C_RenderHex>(e);
        draw_hex_filled(wp.pos, rd.size, Color{ 70, 120, 200, 70 }, Color{ 120,170,255, 200 });
    }


    // Selected on top of that
    auto selected = r.view<C_WorldPos, C_RenderHex, T_Selected>();
    for (auto e : selected) {
        const auto& wp = selected.get<C_WorldPos>(e);
        const auto& rd = selected.get<C_RenderHex>(e);
        draw_hex_filled(wp.pos, rd.size, Color{ 220, 190, 60, 70 }, Color{ 255, 220, 80, 220 });
    }


    EndMode2D();
}


// Update hover/selection tags based on mouse
static void sys_pick(entt::registry& r, const Camera2D& cam, float hexSize,
    const std::unordered_map<std::uint64_t, entt::entity>& index) {
    // Clear old hover tag
    auto hov = r.view<T_Hovered>();
    for (auto e : hov) r.remove<T_Hovered>(e);


    // Mouse world -> hex
    Vector2 mouse = GetMousePosition();
    Vector2 world = GetScreenToWorld2D(mouse, cam);
    Hex h = hex_round(pixel_to_hex(world, hexSize));


    auto it = index.find(hex_key(h));
    if (it != index.end()) {
        r.emplace_or_replace<T_Hovered>(it->second);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            // Clear previous selection and set new
            auto sel = r.view<T_Selected>();
            for (auto e : sel) r.remove<T_Selected>(e);
            r.emplace_or_replace<T_Selected>(it->second);
        }
    }
}








#pragma endregion

