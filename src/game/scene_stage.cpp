#include "scene_stage.hpp"

#include "bn_bg_palettes.h"
#include "bn_color.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_regular_bg_items_stage_stub.h"

namespace doge
{

scene_stage::scene_stage() :
    _bg(bn::regular_bg_items::stage_stub.create_bg(0, 0))
{
    _ewram_proof[0] = 'D';
    _ewram_proof[ewram_proof_bytes - 1] = 'B';
    bn::bg_palettes::set_transparent_color(bn::color(2, 4, 2));
    BN_LOG("scene stage stub");
    BN_LOG("stage sizeof: ", int(sizeof(scene_stage)));
    BN_LOG("proof marks: ", int(_ewram_proof[0]), " ", int(_ewram_proof[ewram_proof_bytes - 1]));
    BN_LOG("IWRAM static: ", bn::memory::used_static_iwram());
    BN_LOG("EWRAM alloc: ", bn::memory::used_alloc_ewram());
}

bn::optional<scene_id> scene_stage::update()
{
    if(bn::keypad::start_pressed())
    {
        return scene_id::title;
    }

    return bn::nullopt;
}

}
