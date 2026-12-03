// Function: je_crt_0046d520
// Address:  0x0046d520 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:19:51.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046d520
/*
 * Notes:
 * Engine_Runtime_CRT.cpp C++ __thiscall default constructor (VA 0x0046D520, 183 bytes, returns `this` in EAX, 0 stack arguments) for a 0x110-byte derived animation/resource object. Object layout: offsets +0x00..+0xc7 belong to the base class initialized via je_anim_0046b820 (which has a non-trivial destructor, advancing the MSVC /EHsc unwind state from -1 to 0); offsets +0xc8..+0xd8 hold five 32-bit scalar fields zeroed in the constructor body; offsets +0xdc..+0xef and +0xf0..+0x103 hold two 0x14-byte resource-holder members (each embeds a 16-byte resource-ref core constructed by je_res_00654d20 plus a 4-byte handle at +0x10, with a trivial destructor so EH state remains 0); offsets +0x104..+0x10f hold a 12-byte dynamic array member (data/count/capacity zero-initialized inline) whose non-trivial destructor advances the EH state to 1 before body calls. In the body, +0xc8/+0xcc/+0xd0 are cleared before resetting the first resource holder via an inlined Reset() (calling je_res_00655210 with a shared 16-byte hidden sret stack temporary at [esp+0x14] and flag 0, then clearing [ebx+0x10]), followed by zeroing +0xd4/+0xd8 and resetting the second resource holder (clearing [ebp+0x10]). Keeping Reset() as an inlined member method is essential so MSVC addresses handle writes through [ebx+0x10] and [ebp+0x10] rather than [esi+0xec]/[esi+0x100]. Exception edge case: if either je_res_00655210 call throws, the SEH frame unwinds both the array at +0x104 (state 1) and the base subobject at +0x00 (state 0).
 */

#include "je_common.h"

struct ResToken {
    uint32_t data[4];
};

struct AnimBase {
    uint8_t pad[0xc8];
    AnimBase();
    ~AnimBase();
};

struct ResRefCore {
    uint32_t words[4];
    ResRefCore();
    ResToken Clear(uint32_t flags);
};

struct ResHolder {
    ResRefCore res;
    uint32_t handle;

    ResHolder() : handle(0) {}
    void Reset() {
        res.Clear(0);
        handle = 0;
    }
};

struct EntryArray {
    void *data;
    uint32_t count;
    uint32_t capacity;

    EntryArray() : data(0), count(0), capacity(0) {}
    ~EntryArray();
};

struct sub_0046d520 : public AnimBase {
    uint32_t m_c8;
    uint32_t m_cc;
    uint32_t m_d0;
    uint32_t m_d4;
    uint32_t m_d8;
    ResHolder m_resA;
    ResHolder m_resB;
    EntryArray m_entries;

    sub_0046d520();
};

sub_0046d520::sub_0046d520() {
    m_c8 = 0;
    m_cc = 0;
    m_d0 = 0;
    m_resA.Reset();
    m_d4 = 0;
    m_d8 = 0;
    m_resB.Reset();
}
