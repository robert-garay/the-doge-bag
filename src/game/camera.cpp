#include "camera.hpp"

#include "bn_math.h"
#include "player.hpp"

namespace doge
{

camera_2d::camera_2d() :
    _cam(bn::camera_ptr::create(0, 0))
{
}

void camera_2d::update(const player& p, bn::fixed map_w, bn::fixed map_h)
{
    bn::fixed target_x = p.feet().x() + feel::cam_lead * p.facing();
    bn::fixed target_y = p.feet().y();
    if(! p.grounded())
    {
        target_y += feel::cam_lead_y;
    }

    bn::fixed cx = _cam.x();
    bn::fixed cy = _cam.y();
    const bn::fixed dx = target_x - cx;
    const bn::fixed dy = target_y - cy;

    if(bn::abs(dx) > feel::cam_dead_x)
    {
        cx += dx * feel::cam_lerp;
    }
    if(bn::abs(dy) > feel::cam_dead_y)
    {
        cy += dy * feel::cam_lerp;
    }

    const bn::fixed max_x = map_w / 2 - 120;
    const bn::fixed max_y = map_h / 2 - 80;
    if(cx > max_x)
    {
        cx = max_x;
    }
    if(cx < -max_x)
    {
        cx = -max_x;
    }
    if(cy > max_y)
    {
        cy = max_y;
    }
    if(cy < -max_y)
    {
        cy = -max_y;
    }

    _cam.set_position(cx, cy);
}

}
