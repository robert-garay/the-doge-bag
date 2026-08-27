#ifndef DOGE_SCENE_STAGE_HPP
#define DOGE_SCENE_STAGE_HPP

#include "bn_optional.h"
#include "bn_regular_bg_ptr.h"
#include "camera.hpp"
#include "physics.hpp"
#include "player.hpp"
#include "scene.hpp"

namespace doge
{

class scene_stage : public scene
{
public:
    scene_stage();

    [[nodiscard]] bn::optional<scene_id> update() final;

private:
    camera_2d _cam;
    bn::regular_bg_ptr _bg;
    collision_map _col;
    player _player;
    uint16_t _frames = 0;
};

}

#endif
