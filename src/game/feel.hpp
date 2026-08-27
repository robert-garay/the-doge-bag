#pragma once

#include "bn_common.h"
#include "bn_fixed.h"

namespace feel
{

using fx = bn::fixed;

constexpr fx walk_speed      = fx(5) / 4;
constexpr fx run_speed       = fx(2);
constexpr fx accel_ground    = fx(737) / 4096;
constexpr fx accel_air       = fx(369) / 4096;
constexpr fx friction_ground = fx(901) / 4096;
constexpr fx friction_air    = fx(123) / 4096;
constexpr fx skid_boost      = fx(328) / 4096;

constexpr fx jump_vel        = fx(-18637) / 4096;
constexpr fx jump_vel_cut    = fx(1843) / 4096;
constexpr fx grav            = fx(983) / 4096;
constexpr fx grav_apex       = fx(491) / 4096;
constexpr fx apex_window     = fx(2253) / 4096;
constexpr fx fall_max        = fx(19661) / 4096;
constexpr int coyote_frames  = 6;
constexpr int buffer_frames  = 8;
constexpr int jump_hold_max  = 12;

constexpr int landing_lag    = 2;
constexpr int hitstop_frames = 8;
constexpr int invuln_frames  = 90;
constexpr int squash_land_fr = 4;
constexpr int stretch_jump_fr= 3;

constexpr fx cam_lead        = fx(28);
constexpr fx cam_lead_y      = fx(12);
constexpr fx cam_lerp        = fx(491) / 4096;
constexpr fx cam_dead_x      = fx(16);
constexpr fx cam_dead_y      = fx(10);
constexpr int cam_shake_hit  = 3;
constexpr fx cam_shake_amp   = fx(1);

constexpr fx stomp_vel       = fx(-10240) / 4096;
constexpr int coin_magnet_px = 12;
constexpr int coin_sing_max  = 8;
constexpr int checkpoint_auto= 1;

constexpr int sprite_w       = 32;
constexpr int sprite_h       = 32;
constexpr fx box_w           = fx(12);
constexpr fx box_h           = fx(22);
constexpr fx box_ox          = fx(-6);
constexpr fx box_oy          = fx(-22);
constexpr fx sprite_from_feet_y = fx(-16);
constexpr fx orb_speed          = fx(5) / 2;
constexpr int orb_ttl           = 90;

constexpr fx test_map_w      = fx(512);
constexpr fx test_map_h      = fx(256);
constexpr int test_tiles_w   = 32;
constexpr int test_tiles_h   = 16;
constexpr int tile_size      = 16;

constexpr uint8_t col_solid  = 1 << 0;
constexpr uint8_t col_oneway = 1 << 1;
constexpr uint8_t col_hazard = 1 << 2;

}
