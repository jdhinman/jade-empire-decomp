// Function: je_audio_006767e0
// Address:  0x006767e0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:24.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006767e0
/*
 * Notes:
 * Accessor with a vestigial parameter: caller passes one dword (probably a channel/index selector from a vtable-compatible signature) but the implementation ignores it and returns the object dword at +0x20 (current playback position/state). ret 0x4 callee cleanup confirms __thiscall with one stack arg. Mods wanting indexed access must read the arg through to a real index — this slot always answers about the whole object.
 */

#include "je_common.h"

struct AudioChannel {
    uint8_t pad00[0x20];
    uint32_t slot20;
    uint32_t sub_006767e0(uint32_t unused);
};

uint32_t AudioChannel::sub_006767e0(uint32_t unused)
{
    return slot20;
}
