// Function: je_crt_00519f20
// Address:  0x00519f20 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:10:53.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519f20
/*
 * Notes:
 * Purpose: Creates, normalizes, and registers a 0x58-byte runtime effect/handle descriptor, returning its unique 32-bit identifier. Calling convention & ABI: Although the static ABI heuristic reports __stdcall (ret 0xc) because ECX is never explicitly read by instructions in this body, sub_00519f20 is actually a __thiscall class method (EffectFactory::sub_00519f20) that forwards its incoming ECX this-pointer directly to EffectFactory::BuildDescriptor (je_crt_00519af0), a __thiscall method returning the 0x58-byte descriptor by value via a hidden stack return pointer ([esp+0x00]). Keeping ECX live across the argument pushes forces MSVC .NET 2003 to use only EAX and EDX for loading the three 32-bit arguments and the hidden return slot, which in turn leaves EAX free for the later address calculation when calling EffectRegistry::Register (je_crt_0051ae50) so ECX is loaded from the global registry pointer first. Struct layout (EffectDescriptor, 0x58 bytes): +0x04 float m_duration (if <= 0.0f via x87 fcomp/fnstsw/test ah,0x41/jp, clamped to -1.0f sentinel 0xbf800000 and +0x14 m_activeFlag cleared to 0); +0x1c uint32_t m_id (if 0, allocated from post-incremented global counter g_nextDescriptorId); +0x2c uint32_t m_committedId (set to the registered ID immediately before the destructor je_crt_004715a0 runs, likely so cleanup knows ownership was transferred). SEH & stack coalescing: Standard /EHsc frame (fs:0x0) transitions state -1 -> 0 after BuildDescriptor constructs the local descriptor, then 0 -> 1 after a 4-byte local polymorphic object (virtual destructor, inlined away on the normal exit path) initializes its vtable pointer into the dead third parameter slot [esp+0x70] via MSVC stack-slot coalescing, and resets directly to -1 before ~EffectDescriptor. Edge cases: NaN durations take the jp branch (leaving duration and +0x14 untouched); non-zero preset IDs bypass the global counter increment.
 */

#include "je_common.h"

struct EffectDescriptor {
    uint32_t m_header;
    float m_duration;
    uint32_t m_reserved08[3];
    uint32_t m_activeFlag;
    uint32_t m_reserved18;
    uint32_t m_id;
    uint32_t m_reserved20[3];
    uint32_t m_committedId;
    uint32_t m_reserved30[10];
    ~EffectDescriptor();
};

struct ScopeTag {
    virtual ~ScopeTag() {}
};

struct EffectRegistry {
    void Register(EffectDescriptor* descriptor, uint32_t id);
};

extern uint32_t g_nextDescriptorId;
extern EffectRegistry* g_effectRegistry;

struct EffectFactory {
    EffectDescriptor BuildDescriptor(uint32_t primaryArg, uint32_t secondaryArg, uint32_t flagsArg);
    uint32_t sub_00519f20(uint32_t primaryArg, uint32_t secondaryArg, uint32_t flagsArg);
};

uint32_t EffectFactory::sub_00519f20(uint32_t primaryArg, uint32_t secondaryArg, uint32_t flagsArg) {
    EffectDescriptor descriptor = BuildDescriptor(primaryArg, secondaryArg, flagsArg);
    ScopeTag scopeTag;
    if (descriptor.m_duration <= 0.0f) {
        descriptor.m_duration = -1.0f;
        descriptor.m_activeFlag = 0;
    }
    uint32_t id = descriptor.m_id;
    if (id == 0) {
        id = g_nextDescriptorId++;
    }
    g_effectRegistry->Register(&descriptor, id);
    descriptor.m_committedId = id;
    return id;
}
