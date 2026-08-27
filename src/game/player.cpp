#include "player.hpp"

#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_math.h"
#include "bn_sprite_items_elon.h"

namespace doge
{

player::player(bn::fixed_point feet, const bn::camera_ptr& camera) :
    _pos(feet),
    _sprite(bn::sprite_items::elon.create_sprite(feet.x(), feet.y() + feel::sprite_from_feet_y))
{
    _sprite.set_camera(camera);
    _sync_sprite();
}

bn::fixed_rect player::hitbox() const
{
    return bn::fixed_rect(_pos + bn::fixed_point(feel::box_ox + feel::box_w / 2,
                                                feel::box_oy + feel::box_h / 2),
                          bn::fixed_size(feel::box_w, feel::box_h));
}

void player::_poll_jump()
{
    if(bn::keypad::a_pressed())
    {
        _buffer = feel::buffer_frames;
    }
}

void player::_integrate_run()
{
    const bool left = bn::keypad::left_held();
    const bool right = bn::keypad::right_held();
    const feel::fx max_speed = bn::keypad::b_held() ? feel::run_speed : feel::walk_speed;
    const feel::fx accel = _grounded ? feel::accel_ground : feel::accel_air;
    const feel::fx friction = _grounded ? feel::friction_ground : feel::friction_air;

    int dir = 0;
    if(left && ! right)
    {
        dir = -1;
    }
    else if(right && ! left)
    {
        dir = 1;
    }

    if(dir != 0)
    {
        _facing = int8_t(dir);
        feel::fx a = accel;
        if((_vel.x() > 0 && dir < 0) || (_vel.x() < 0 && dir > 0))
        {
            a += feel::skid_boost;
        }
        _vel.set_x(_vel.x() + a * dir);
        if(_vel.x() > max_speed)
        {
            _vel.set_x(max_speed);
        }
        if(_vel.x() < -max_speed)
        {
            _vel.set_x(-max_speed);
        }
    }
    else
    {
        if(_vel.x() > friction)
        {
            _vel.set_x(_vel.x() - friction);
        }
        else if(_vel.x() < -friction)
        {
            _vel.set_x(_vel.x() + friction);
        }
        else
        {
            _vel.set_x(0);
        }
    }
}

void player::_integrate_jump()
{
    const bool want_jump = bn::keypad::a_pressed() || _buffer > 0;
    if(want_jump && (_grounded || _coyote > 0))
    {
        _vel.set_y(feel::jump_vel);
        _hold = feel::jump_hold_max;
        _cut = 0;
        _coyote = 0;
        _buffer = 0;
        _grounded = false;
        _state = state::jump;
    }

    if(bn::keypad::a_held() && _hold > 0 && _vel.y() < 0)
    {
        --_hold;
    }
    else if(_cut == 0 && ! bn::keypad::a_held() && _vel.y() < 0)
    {
        _vel.set_y(_vel.y() * feel::jump_vel_cut);
        _hold = 0;
        _cut = 1;
    }

    const feel::fx ay = bn::abs(_vel.y()) < feel::apex_window ? feel::grav_apex : feel::grav;
    feel::fx vy = _vel.y() + ay;
    if(vy > feel::fall_max)
    {
        vy = feel::fall_max;
    }
    _vel.set_y(vy);
}

void player::_sync_sprite()
{
    _sprite.set_position(_pos.x(), _pos.y() + feel::sprite_from_feet_y);
    _sprite.set_horizontal_flip(_facing < 0);
}

void player::update(const collision_map& map)
{
    if(_land_lag > 0)
    {
        --_land_lag;
        _sync_sprite();
        return;
    }

    _poll_jump();
    _integrate_run();
    _integrate_jump();

    _pos += _vel;

    const bool was_grounded = _grounded;
    _grounded = map.resolve(_pos, _vel);

    if(_grounded)
    {
        _cut = 0;
        _hold = 0;
        _coyote = feel::coyote_frames;
        if(! was_grounded)
        {
            _land_lag = feel::landing_lag;
        }
        _state = bn::abs(_vel.x()) > 0 ? state::run : state::idle;
    }
    else
    {
        if(_coyote > 0)
        {
            --_coyote;
        }
        _state = _vel.y() < 0 ? state::jump : state::fall;
    }

    if(_buffer > 0)
    {
        --_buffer;
    }

    if(bn::keypad::select_held() && bn::keypad::l_held())
    {
        BN_LOG("feet ", _pos.x(), " ", _pos.y(), " vel ", _vel.x(), " ", _vel.y());
    }

    _sync_sprite();
}

}
