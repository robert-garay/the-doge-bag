#include "bn_core.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_optional.h"
#include "bn_unique_ptr.h"

#include "scene.hpp"
#include "scene_stage.hpp"
#include "scene_title.hpp"

extern volatile const char SAVE_ID[12];

namespace
{
    constexpr int scene_switch_wait_frames = 12;
}

int main()
{
    bn::core::init();

    // Keep the GBATEK save-type string reachable after LTO.
    volatile char save_id_touch = SAVE_ID[0];
    (void)save_id_touch;

    BN_LOG("the-doge-bag PR3");
    BN_LOG("sizeof title: ", int(sizeof(doge::scene_title)));
    BN_LOG("sizeof stage: ", int(sizeof(doge::scene_stage)));
    BN_LOG("IWRAM static: ", bn::memory::used_static_iwram());
    BN_LOG("EWRAM static: ", bn::memory::used_static_ewram());
    BN_LOG("EWRAM alloc: ", bn::memory::used_alloc_ewram());
    BN_LOG("ROM bytes: ", bn::memory::used_rom());

    // unique_ptr after init → EWRAM heap (Butano FAQ). Not a stack local.
    bn::unique_ptr<doge::scene> scene = doge::make_scene(doge::scene_id::title);
    bn::optional<doge::scene_id> next_scene;
    int wait_frames = 0;

    while(true)
    {
        if(scene)
        {
            next_scene = scene->update();
        }

        bn::core::update();

        if(next_scene)
        {
            if(scene)
            {
                scene.reset();
                wait_frames = scene_switch_wait_frames;
            }

            --wait_frames;

            if(! wait_frames)
            {
                scene = doge::make_scene(*next_scene);
                next_scene.reset();
            }
        }
    }
}
