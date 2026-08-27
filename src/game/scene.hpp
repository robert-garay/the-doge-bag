#ifndef DOGE_SCENE_HPP
#define DOGE_SCENE_HPP

#include "bn_common.h"
#include "bn_optional.h"
#include "bn_unique_ptr.h"

namespace doge
{

enum class scene_id : uint8_t
{
    title,
    stage,    // PR2 placeholder; real stage in PR3+
    map,      // PR9
    results,  // PR8
};

class scene
{
public:
    virtual ~scene() = default;

    // Return a new id to switch. Empty = stay.
    [[nodiscard]] virtual bn::optional<scene_id> update() = 0;

protected:
    scene() = default;
};

[[nodiscard]] bn::unique_ptr<scene> make_scene(scene_id id);

}

#endif
