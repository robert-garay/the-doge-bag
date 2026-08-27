#ifndef DOGE_SCENE_TITLE_HPP
#define DOGE_SCENE_TITLE_HPP

#include "bn_regular_bg_ptr.h"
#include "scene.hpp"

namespace doge
{

class scene_title : public scene
{
public:
    scene_title();

    [[nodiscard]] bn::optional<scene_id> update() final;

private:
    bn::regular_bg_ptr _bg;
};

}

#endif
