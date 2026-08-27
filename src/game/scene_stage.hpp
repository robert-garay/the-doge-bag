#ifndef DOGE_SCENE_STAGE_HPP
#define DOGE_SCENE_STAGE_HPP

#include "bn_regular_bg_ptr.h"
#include "scene.hpp"

namespace doge
{

// Placeholder stage. The 24 KB pad is the PR2 proof: this object must
// live on the EWRAM heap. IWRAM leftover after Butano is ~22 KB, so a
// stack-local stage would overflow.
class scene_stage : public scene
{
public:
    scene_stage();

    [[nodiscard]] bn::optional<scene_id> update() final;

private:
    static constexpr int ewram_proof_bytes = 24 * 1024;

    bn::regular_bg_ptr _bg;
    alignas(4) char _ewram_proof[ewram_proof_bytes];
};

}

#endif
