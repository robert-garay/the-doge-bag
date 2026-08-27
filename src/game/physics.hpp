#ifndef DOGE_PHYSICS_HPP
#define DOGE_PHYSICS_HPP

#include "bn_fixed.h"
#include "bn_fixed_point.h"
#include "feel.hpp"

namespace doge
{

class collision_map
{
public:
    collision_map();

    [[nodiscard]] uint8_t flags_at(bn::fixed x, bn::fixed y) const;
    [[nodiscard]] bool solid_at(bn::fixed x, bn::fixed y) const;

    // Axis-separated AABB vs 16×16 solids. Mutates pos/vel. Returns grounded.
    bool resolve(bn::fixed_point& pos, bn::fixed_point& vel) const;

    [[nodiscard]] bn::fixed map_w() const { return feel::test_map_w; }
    [[nodiscard]] bn::fixed map_h() const { return feel::test_map_h; }

private:
    uint8_t _cells[feel::test_tiles_h][feel::test_tiles_w];
};

}

#endif
