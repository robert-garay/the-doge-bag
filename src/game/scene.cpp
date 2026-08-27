#include "scene.hpp"

#include "bn_assert.h"
#include "scene_stage.hpp"
#include "scene_title.hpp"

namespace doge
{

bn::unique_ptr<scene> make_scene(scene_id id)
{
    switch(id)
    {
    case scene_id::title:
        return bn::make_unique<scene_title>();

    case scene_id::stage:
        return bn::make_unique<scene_stage>();

    default:
        BN_ERROR("unhandled scene_id: ", int(id));
        return bn::unique_ptr<scene>();
    }
}

}
