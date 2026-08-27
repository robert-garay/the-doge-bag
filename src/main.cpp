#include "bn_bg_palettes.h"
#include "bn_color.h"
#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_log.h"
#include "bn_memory.h"
#include "bn_regular_bg_items_title.h"
#include "bn_regular_bg_ptr.h"

extern volatile const char SAVE_ID[12];

int main()
{
    bn::core::init();

    // Keep the GBATEK save-type string reachable after LTO.
    volatile char save_id_touch = SAVE_ID[0];
    (void)save_id_touch;

    BN_LOG("the-doge-bag PR1");
    BN_LOG("IWRAM static: ", bn::memory::used_static_iwram());
    BN_LOG("EWRAM static: ", bn::memory::used_static_ewram());
    BN_LOG("ROM bytes: ", bn::memory::used_rom());

    // Color 0 in the title BMP is unused transparent; match the navy fill.
    bn::bg_palettes::set_transparent_color(bn::color(3, 2, 6));

    bn::regular_bg_ptr title = bn::regular_bg_items::title.create_bg(0, 0);
    (void)title;

    while(true)
    {
        bn::core::update();
    }
}
