#ifndef DOGE_CAMERA_HPP
#define DOGE_CAMERA_HPP

#include "bn_camera_ptr.h"
#include "bn_fixed.h"
#include "feel.hpp"

namespace doge
{

class player;

class camera_2d
{
public:
    camera_2d();

    [[nodiscard]] const bn::camera_ptr& ptr() const { return _cam; }

    void update(const player& p, bn::fixed map_w, bn::fixed map_h);

private:
    bn::camera_ptr _cam;
};

}

#endif
