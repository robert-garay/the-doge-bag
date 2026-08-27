#include "scene_title.hpp"

#include "bn_bg_palettes.h"
#include "bn_color.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_regular_bg_items_title.h"

namespace doge
{

scene_title::scene_title() :
    _bg(bn::regular_bg_items::title.create_bg(0, 0))
{
    bn::bg_palettes::set_transparent_color(bn::color(3, 2, 6));
    BN_LOG("scene title");
    BN_LOG("IWRAM static: ", bn::memory::used_static_iwram());
    BN_LOG("EWRAM alloc: ", bn::memory::used_alloc_ewram());
}

bn::optional<scene_id> scene_title::update()
{
    if(bn::keypad::start_pressed())
    {
        return scene_id::stage;
    }

    return bn::nullopt;
}

}
