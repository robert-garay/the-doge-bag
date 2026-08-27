#include "scene_stage.hpp"

#include "bn_bg_palettes.h"
#include "bn_color.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_regular_bg_items_test_room.h"
#include "feel.hpp"

namespace doge
{

namespace
{
    constexpr bn::fixed_point spawn_feet(-184, 48);
}

scene_stage::scene_stage() :
    _cam(),
    _bg(bn::regular_bg_items::test_room.create_bg(0, 0)),
    _col(),
    _player(spawn_feet, _cam.ptr())
{
    _bg.set_camera(_cam.ptr());
    bn::bg_palettes::set_transparent_color(bn::color(4, 6, 10));
    BN_LOG("scene stage greybox");
    BN_LOG("IWRAM static: ", bn::memory::used_static_iwram());
    BN_LOG("EWRAM alloc: ", bn::memory::used_alloc_ewram());
}

bn::optional<scene_id> scene_stage::update()
{
    if(bn::keypad::start_pressed())
    {
        return scene_id::title;
    }

    _player.update(_col);
    _cam.update(_player, feel::test_map_w, feel::test_map_h);
    ++_frames;
    if(_frames == 90)
    {
        BN_LOG("feet 90f ", _player.feet().x(), " ", _player.feet().y(),
               " grounded ", int(_player.grounded()));
    }
    return bn::nullopt;
}

}
