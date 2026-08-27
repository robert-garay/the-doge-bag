#ifndef DOGE_PLAYER_HPP
#define DOGE_PLAYER_HPP

#include "bn_camera_ptr.h"
#include "bn_fixed_point.h"
#include "bn_fixed_rect.h"
#include "bn_sprite_ptr.h"
#include "feel.hpp"
#include "physics.hpp"

namespace doge
{

class player
{
public:
    enum class state : uint8_t
    {
        idle, run, jump, fall
    };

    player(bn::fixed_point feet, const bn::camera_ptr& camera);

    void update(const collision_map& map);

    [[nodiscard]] bn::fixed_point feet() const { return _pos; }
    [[nodiscard]] int facing() const { return _facing; }
    [[nodiscard]] bool grounded() const { return _grounded; }
    [[nodiscard]] bn::fixed_rect hitbox() const;

private:
    void _poll_jump();
    void _integrate_jump();
    void _integrate_run();
    void _sync_sprite();

    bn::fixed_point _pos;
    bn::fixed_point _vel;
    state _state = state::idle;
    int8_t _facing = 1;
    uint8_t _coyote = 0;
    uint8_t _buffer = 0;
    uint8_t _hold = 0;
    uint8_t _cut = 0;
    uint8_t _land_lag = 0;
    bool _grounded = false;
    bn::sprite_ptr _sprite;
};

}

#endif
