// Function: je_ai_00476f00
// Address:  0x00476f00 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T23:07:14.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476f00
/*
 * Notes:
 * AI_Pathing_WalkMesh helper that stamps palette bytes into a destination surface, likely filling a walk-mesh or terrain grid. Calling convention: __thiscall member (this in ECX, one 4-byte stack argument, callee cleans with ret 0x4). Destination layout: int stride at +0x0c and a byte buffer pointer at +0x14. Source layout: int count at +0, int height at +4, palette row pointer at +8 (may be null), int base at +0xc. Per outer step the palette row byte selects the value: 0 is clamped to 1, a null palette yields 0xff. The write index is column*stride + row + base; a 0xfe value never overwrites an existing 0xfd marker, preserving sentinel cells. The row counter wraps at height and bumps the column, so traversal is column-major while the palette is indexed by the outer counter. Returns 0. The shared increment block is why MSVC rotates both counters into one back edge.
 */

#include "je_common.h"

struct SrcMap {
    int32_t count;    // +0x00
    int32_t height;   // +0x04
    uint8_t* bits;    // +0x08
    int32_t base;     // +0x0c
};

struct DstSurface {
    int32_t _pad0[3];  // +0x00
    int32_t stride;    // +0x0c
    int32_t _pad1;     // +0x10
    uint8_t* pixels;   // +0x14

    int Blit(SrcMap* src);
};

int DstSurface::Blit(SrcMap* src) {
    int base = src->base;
    int x = 0;
    int i = 0;
    for (int y = 0; y < src->count; y++) {
        uint8_t c;
        if (src->bits) {
            c = src->bits[y];
            if (c <= 0) {
                c = 1;
            }
        } else {
            c = 0xff;
        }
        int off = stride * x + i + base;
        if (c != 0xfe || pixels[off] != 0xfd) {
            pixels[off] = c;
        }
        if (++i >= src->height) {
            i = 0;
            ++x;
        }
    }
    return 0;
}
