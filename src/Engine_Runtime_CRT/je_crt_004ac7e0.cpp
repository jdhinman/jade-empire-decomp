// Function: je_crt_004ac7e0
// Address:  0x004ac7e0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:23.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ac7e0
/*
 * Notes:
 * Purpose: C++ __thiscall constructor for a 0x44-byte runtime/CRT object (sub_004ac7e0 / je_crt_004ac7e0) that initializes its vftable, zeroes scalar state, queries a sub-object at offset 0xa0 of a global manager via je_game_00424700, and clears twelve consecutive 32-bit fields. Struct layout: +0x00 vftable (4B); +0x04 uint32_t m_field04 (initialized to 0); +0x08..+0x34 twelve 32-bit fields m_field08..m_field34 (48B total, zeroed individually after the call); +0x38 uint32_t m_field38 (assigned return value of je_game_00424700); +0x3c uint8_t m_field3c (1B + 3B alignment padding, initialized to 0); +0x40 uint32_t m_field40 (initialized to 0). ABI and codegen rationale: Uses standard __thiscall constructor convention (this in ECX, returns this in EAX). Putting m_field04, m_field3c, and m_field40 in the member initializer list while explicitly zeroing the 12 fields 0x08..0x34 in the constructor body after the call creates 15 live zero stores spanning the call, prompting MSVC 2003 (/O2 /Oy) to preserve EBX, clear it once with xor ebx, ebx, and reuse EBX/BL across all 15 stores instead of emitting separate xor eax, eax / xor ecx, ecx or rep stosd. Edge cases: Assumes g_pGlobalMgr and its sub-pointer at +0xa0 are non-null prior to construction, and no SEH unwind frame is emitted since no subobjects with destructors are constructed.
 */

#include "je_common.h"

struct SubObj {
    uint32_t je_game_00424700();
};

struct GlobalMgr {
    uint8_t pad[0xa0];
    SubObj* sub;
};

extern GlobalMgr* g_pGlobalMgr;

class TargetClass {
public:
    virtual void Reset();
    TargetClass();

    uint32_t m_field04;
    uint32_t m_field08;
    uint32_t m_field0c;
    uint32_t m_field10;
    uint32_t m_field14;
    uint32_t m_field18;
    uint32_t m_field1c;
    uint32_t m_field20;
    uint32_t m_field24;
    uint32_t m_field28;
    uint32_t m_field2c;
    uint32_t m_field30;
    uint32_t m_field34;
    uint32_t m_field38;
    uint8_t  m_field3c;
    uint32_t m_field40;
};

TargetClass::TargetClass()
    : m_field04(0)
    , m_field3c(0)
    , m_field40(0)
{
    m_field38 = g_pGlobalMgr->sub->je_game_00424700();
    m_field08 = 0;
    m_field0c = 0;
    m_field10 = 0;
    m_field14 = 0;
    m_field18 = 0;
    m_field1c = 0;
    m_field20 = 0;
    m_field24 = 0;
    m_field28 = 0;
    m_field2c = 0;
    m_field30 = 0;
    m_field34 = 0;
}
