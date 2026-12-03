// Function: je_anim_0045eaf0
// Address:  0x0045eaf0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:51:20.307Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045eaf0
/*
 * Notes:
 * Initializes a 48-byte Odyssey skeleton animation channel/pool descriptor: sets the default slot capacity (+0x08) to 200 (0xC8), zeroes all active node pointers, blend/priority fields, and tick counters, and marks activeHandle (+0x28) as invalid (-1). Modders increasing simultaneous skeletal animation channels in high-density combat scenes can inspect offset +0x08 where the 200-entry default capacity is established.
 */

#include "je_common.h"

struct OdysseyAnimPool {
    void* activeNodes;
    uint32_t usedCount;
    uint32_t capacity;
    uint32_t flags;
    uint32_t freeHead;
    uint32_t totalAllocated;
    uint32_t blendMode;
    uint32_t priority;
    uint32_t currentTick;
    uint32_t lastUpdateTick;
    int32_t activeHandle;
    uint32_t reserved;

    OdysseyAnimPool* sub_0045eaf0();
};

OdysseyAnimPool* OdysseyAnimPool::sub_0045eaf0() {
    usedCount = 0;
    capacity = 200;
    freeHead = 0;
    totalAllocated = 0;
    activeNodes = 0;
    flags = 0;
    priority = 0;
    blendMode = 0;
    currentTick = 0;
    lastUpdateTick = 0;
    reserved = 0;
    activeHandle = -1;
    return this;
}
