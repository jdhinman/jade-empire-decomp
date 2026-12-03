// Function: je_anim_004fe180
// Address:  0x004fe180 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:53:54.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe180
/*
 * Notes:
 * Initializes an Odyssey skeletal/motion 2D bounding interval structure to an empty inverted accumulator state: zeroes the owner pointer (+0x00), flags (+0x04), and sample counter (+0x08), and sets minX/minY (+0x0C, +0x14) to +FLT_MAX (0x7F7FFFFF) and maxX/maxY (+0x10, +0x18) to -FLT_MAX (0xFF7FFFFF) so the first accumulated keyframe point unconditionally clamps both axes. Callers reading min/max extents must check sampleCount or minX <= maxX before consuming bounds.
 */

#include "je_common.h"

struct OdysseyAnimBounds2D {
    void* ownerNode;
    uint32_t boundFlags;
    uint32_t sampleCount;
    float minX;
    float maxX;
    float minY;
    float maxY;

    OdysseyAnimBounds2D* sub_004fe180();
};

OdysseyAnimBounds2D* OdysseyAnimBounds2D::sub_004fe180() {
    boundFlags = 0;
    sampleCount = 0;
    ownerNode = 0;
    minX = 3.402823466e+38f;
    maxX = -3.402823466e+38f;
    minY = 3.402823466e+38f;
    maxY = -3.402823466e+38f;
    return this;
}
