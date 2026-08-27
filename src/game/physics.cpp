#include "physics.hpp"

#include "bn_math.h"

namespace doge
{

namespace
{
    constexpr int ts = feel::tile_size;

    int world_to_col(bn::fixed x)
    {
        return ((x + feel::test_map_w / 2) / ts).floor_integer();
    }

    int world_to_row(bn::fixed y)
    {
        return ((y + feel::test_map_h / 2) / ts).floor_integer();
    }

    bn::fixed col_left(int col)
    {
        return bn::fixed(col * ts) - feel::test_map_w / 2;
    }

    bn::fixed row_top(int row)
    {
        return bn::fixed(row * ts) - feel::test_map_h / 2;
    }
}

collision_map::collision_map()
{
    for(int r = 0; r < feel::test_tiles_h; ++r)
    {
        for(int c = 0; c < feel::test_tiles_w; ++c)
        {
            _cells[r][c] = 0;
        }
    }

    // Floor on row 11 (world y = 48 at the tile top). Side walls.
    // Walk gap: 2 tiles (32 px, in the 32–40 walkable band).
    // Run gap: 3 tiles (48 px, B-run exam).
    for(int c = 0; c < feel::test_tiles_w; ++c)
    {
        const bool walk_gap = (c == 12 || c == 13);
        const bool run_gap = (c >= 20 && c <= 22);
        if(! walk_gap && ! run_gap)
        {
            _cells[11][c] = feel::col_solid;
        }

        for(int r = 12; r < feel::test_tiles_h; ++r)
        {
            _cells[r][c] = feel::col_solid;
        }
    }

    for(int r = 0; r < feel::test_tiles_h; ++r)
    {
        _cells[r][0] = feel::col_solid;
        _cells[r][feel::test_tiles_w - 1] = feel::col_solid;
    }
}

uint8_t collision_map::flags_at(bn::fixed x, bn::fixed y) const
{
    const int c = world_to_col(x);
    const int r = world_to_row(y);
    if(c < 0 || c >= feel::test_tiles_w || r < 0 || r >= feel::test_tiles_h)
    {
        return feel::col_solid;
    }

    return _cells[r][c];
}

bool collision_map::solid_at(bn::fixed x, bn::fixed y) const
{
    return (flags_at(x, y) & feel::col_solid) != 0;
}

bool collision_map::resolve(bn::fixed_point& pos, bn::fixed_point& vel) const
{
    const bn::fixed eps = bn::fixed(1) / 16;
    const bn::fixed left = pos.x() + feel::box_ox;
    const bn::fixed right = left + feel::box_w;
    const bn::fixed top = pos.y() + feel::box_oy;

    if(vel.x() != 0)
    {
        const bn::fixed probe_x = vel.x() > 0 ? right : left;
        const bool hit = solid_at(probe_x, top + 2) || solid_at(probe_x, pos.y() - 11) ||
                         solid_at(probe_x, pos.y() - 1);
        if(hit)
        {
            const int c = world_to_col(probe_x);
            if(vel.x() > 0)
            {
                pos.set_x(col_left(c) - feel::box_w - feel::box_ox - eps);
            }
            else
            {
                pos.set_x(col_left(c + 1) - feel::box_ox + eps);
            }
            vel.set_x(0);
        }
    }

    const bn::fixed left2 = pos.x() + feel::box_ox;
    const bn::fixed right2 = left2 + feel::box_w;
    const bn::fixed top2 = pos.y() + feel::box_oy;

    if(vel.y() != 0)
    {
        const bn::fixed probe_y = vel.y() > 0 ? pos.y() : top2;
        const bool hit = solid_at(left2 + 1, probe_y) || solid_at(right2 - 1, probe_y);
        if(hit)
        {
            const int r = world_to_row(probe_y);
            if(vel.y() > 0)
            {
                pos.set_y(row_top(r));
            }
            else
            {
                pos.set_y(row_top(r + 1) - feel::box_oy + eps);
            }
            vel.set_y(0);
        }
    }

    return solid_at(left2 + 1, pos.y() + 1) || solid_at(right2 - 1, pos.y() + 1);
}

}
