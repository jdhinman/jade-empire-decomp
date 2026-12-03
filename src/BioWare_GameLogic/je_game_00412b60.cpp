// Function: je_game_00412b60
// Address:  0x00412b60 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:26:51.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412b60
/*
 * Notes:
 * BioWare_GameLogic.cpp polymorphic C++ constructor (VA 0x00412B60, 134 bytes, __thiscall with 1 stack parameter, ret 0x4, returns `this` in EAX) for a 0x88-byte game-logic object. Struct layout and initialization order: +0x00 holds the vtable pointer installed automatically by the compiler; +0x04 stores the constructor's single `owner` parameter (`[esp+0x4]`); +0x08, +0x18, +0x1C, +0x70, and +0x80 are left uninitialized by this constructor; +0x0C, +0x68, +0x6C, and +0x84 are explicitly zeroed in the constructor body; +0x10..+0x17 is an 8-byte subobject (`InitPair8`, e.g., a default handle/ID pair) whose inline default constructor copies two 32-bit global defaults; +0x20..+0x37 is a 2-element array (`m_arr20[2]`) and +0x38..+0x67 is a 4-element array (`m_arr38[4]`) of 12-byte Aurora/Odyssey-style dynamic array lists (`{ m_pData, m_nNum, m_nAllocated }`), followed by a single 12-byte array list `m_list74` at +0x74..+0x7F. Codegen rationale: the distinctive `lea edx,[eax+0x20]` / `add edx,0xc` and `lea edx,[eax+0x38]` / `add edx,0xc` sequences (including the dead trailing `add edx,0xc` after the last element) are direct artifacts of MSVC .NET 2003 unrolling implicit member-array default-constructor loops when the element constructor is trivial and non-throwing (so no SEH `fs:0x0` frame is emitted under `/EHsc`). Edge cases: no null-check is performed on `owner` or `this`, no dynamic memory is allocated during construction, and the uninitialized padding/state slots (+0x08, +0x18, +0x1C, +0x70, +0x80) must be initialized by callers or subsequent setup methods before reading.
 */

#include "je_common.h"

extern uint32_t g_nDefault10;
extern uint32_t g_nDefault14;

struct InitPair8 {
    uint32_t m_a;
    uint32_t m_b;
    InitPair8() {
        m_a = g_nDefault10;
        m_b = g_nDefault14;
    }
};

struct ArrayList12 {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAllocated;
    ArrayList12() {
        m_pData = 0;
        m_nNum = 0;
        m_nAllocated = 0;
    }
};

struct sub_00412b60 {
    virtual void vfn_00();
    uint32_t m_nOwner;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    InitPair8 m_pair10;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    ArrayList12 m_arr20[2];
    ArrayList12 m_arr38[4];
    uint32_t m_nField68;
    uint32_t m_nField6C;
    uint32_t m_nField70;
    ArrayList12 m_list74;
    uint32_t m_nField80;
    uint32_t m_nField84;

    sub_00412b60(uint32_t owner);
};

sub_00412b60::sub_00412b60(uint32_t owner) {
    m_nOwner = owner;
    m_nField0C = 0;
    m_nField68 = 0;
    m_nField6C = 0;
    m_nField84 = 0;
}
