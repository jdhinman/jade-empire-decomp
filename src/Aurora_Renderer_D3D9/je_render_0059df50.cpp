// Function: je_render_0059df50
// Address:  0x0059df50 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:49:25.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059df50
/*
 * Notes:
 * Synchronizes a render node's cached world/local spatial state from its attached AuroraTransformSource (+0x04): copies the 3D translation Vector3 (+0x10 -> +0x08), rotation Quaternion (+0x1C -> +0x14), and 32-bit visibility/transform flags word (+0x34 -> +0x24). Note that source (+0x04) is dereferenced unconditionally without a NULL check; custom scene-graph attachments or D3D9 render proxies must guarantee a valid transform source pointer before invoking this update pass.
 */

#include "je_common.h"

struct AuroraTransformSource {
    uint8_t pad00[0x10];
    Vector3 position;
    Quaternion orientation;
    uint8_t pad2C[0x08];
    uint32_t transformFlags;
};

struct AuroraSceneNode {
    uint32_t nodeHeader;
    AuroraTransformSource* source;
    Vector3 cachedPosition;
    Quaternion cachedOrientation;
    uint32_t cachedFlags;

    void sub_0059df50();
};

void AuroraSceneNode::sub_0059df50() {
    cachedPosition = source->position;
    cachedOrientation = source->orientation;
    cachedFlags = source->transformFlags;
}
