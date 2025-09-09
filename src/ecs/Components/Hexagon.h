//
// Created by Jari on 07/08/2025.
//

#include "raylib/raylib.h"
#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
#include <string>

#ifndef HEXAGON_H
#define HEXAGON_H

struct Hex { int x, y, z; }; // must satisfy x + y + z == 0
struct FHex { float x,y,z; };


static const std::array<Hex,6> HEX_DIR = {
    Hex{+1,-1, 0}, Hex{+1, 0,-1}, Hex{ 0,+1,-1},
    Hex{-1,+1, 0}, Hex{-1, 0,+1}, Hex{ 0,-1,+1}
};


inline Hex axial_to_hex(int q, int r) { return Hex{ q, -q-r, r }; }
inline std::pair<int,int> hex_to_axial(const Hex& h) { return { h.x, h.z }; }


static inline Vector2 hex_to_pixel(const Hex& h, float size) {
    float q = (float)h.x;
    float r = (float)h.z;
    float x = size * (1.5f * q);
    float y = size * (sqrtf(3.0f) * (r + 0.5f * q));
    return { x, y };
}

static inline FHex pixel_to_hex(Vector2 p, float size) {
    float q = (2.0f/3.0f) * (p.x / size);
    float r = (-1.0f/3.0f) * (p.x / size) + (1.0f/sqrtf(3.0f)) * (p.y / size);
    return FHex{ q, -q - r, r };
}


static Hex hex_round(const FHex& fh) {
    int rx = (int)std::round(fh.x);
    int ry = (int)std::round(fh.y);
    int rz = (int)std::round(fh.z);
    float dx = std::fabs(fh.x - rx);
    float dy = std::fabs(fh.y - ry);
    float dz = std::fabs(fh.z - rz);
    if (dx > dy && dx > dz) rx = -ry - rz;
    else if (dy > dz) ry = -rx - rz;
    else rz = -rx - ry;
    return Hex{rx,ry,rz};
}


static inline Vector2 hex_corner(Vector2 center, float size, int i) {
    float angleDeg = 60.0f * i + 30.0f; // pointy start at 30°
    float angleRad = angleDeg * (PI/180.0f);
    return { center.x + size * cosf(angleRad), center.y + size * sinf(angleRad) };
}


static void draw_hex_outline(Vector2 c, float size, Color color) {
    Vector2 pts[7];
    for (int i=0;i<6;i++) pts[i] = hex_corner(c,size,i);
    pts[6] = pts[0];
    DrawLineStrip(pts, 7, color);
}


static void draw_hex_filled(Vector2 c, float size, Color fill, Color outline) {
    Vector2 p0 = hex_corner(c,size,0);
    for (int i=1;i<5;i++) {
        Vector2 p1 = hex_corner(c,size,i);
        Vector2 p2 = hex_corner(c,size,i+1);
        DrawTriangle(p0, p1, p2, fill);
    }
    draw_hex_outline(c,size,outline);
}


// Pack a cube coordinate into a 64-bit key for hashing (x,y,z in 21 bits each)
static inline std::uint64_t hex_key(const Hex& h) {
    auto pack = [](int v){ return (std::uint64_t)( (std::int64_t)v & 0x1FFFFF ); }; // 21 bits signed
    return (pack(h.x) << 42) | (pack(h.y) << 21) | pack(h.z);
}

#endif //HEXAGON_H
