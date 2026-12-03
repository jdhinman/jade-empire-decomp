// Function: je_game_00408d30
// Address:  0x00408d30 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:18.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408d30
/*
 * Notes:
 * Purpose: Default __thiscall constructor (returning `this` in EAX, taking `this` in ECX with 0 stack arguments) for a derived game logic object in BioWare_GameLogic.cpp whose non-virtual runtime type tag at +0x00 is initialized to 0 in its base constructor and finalized to 4 in the derived constructor body.
 * 
 * Struct Layout & Offsets:
 * - +0x00 (int32_t): Type discriminator (set to 0 in BaseObj::BaseObj, overwritten with 4 in sub_00408d30::sub_00408d30).
 * - +0x04, +0x08 (int32_t): Sentinel fields initialized to -1.
 * - +0x0c (int32_t): Zero-initialized field.
 * - +0x10..+0x5f (0x50 bytes): Embedded SubStruct initialized by its inline default constructor (+0x10 = -1, +0x14/+0x18/+0x1c = 0, +0x20 = 0 for a 64-byte string/buffer head).
 * - +0x60 (int32_t): Sentinel field initialized to -1; +0x64..+0x87 (0x24 bytes) left uninitialized by this constructor.
 * - +0x88..+0x93 (0x0c bytes): First 12-byte container/object constructed via je_crt_00653480 (with a non-trivial destructor tracked by SEH) owned by intermediate base MidBase.
 * - +0x94 (int32_t): Initialized from a 32-bit global default value inside MidBase::MidBase.
 * - +0x98..+0xa3 (0x0c bytes): Second 12-byte container/object constructed via je_crt_00653480.
 * - +0xa4..+0xf3 (0x50 bytes): Second embedded SubStruct (+0xa4 = -1, +0xa8/+0xac/+0xb0 = 0, +0xb4 = 0).
 * - +0xf4 (uint8_t): Flag byte cleared to 0.
 * 
 * ABI, SEH & Codegen Rationale: Under MSVC .NET 2003 (/O2 /EHsc /Oy), constructing BaseObj's SubStruct member at +0x10 before BaseObj's body naturally places the +0x14..+0x20 and +0x10 stores ahead of +0x00..+0x0c and +0x60 while shrink-wrapping `push edi` right before `or edi, -1`. Grouping +0x88 and +0x94 in MidBase ensures MidBase completes storing +0x94 before the derived constructor sets SEH state 0 ([esp+0x18] = 0) and calls je_crt_00653480 on +0x98. Because all stores after +0x98 are non-throwing, MSVC omits a second EH state transition and restores fs:0 directly.
 * 
 * Edge Cases: If je_crt_00653480 throws while constructing +0x98, the SEH unwind handler destroys the already-constructed MidBase subobject (+0x88) using the spilled `this` pointer at [esp+0xc]. Modders extending or allocating this class must allocate at least 0xf5 bytes (0xf8 aligned) and invoke the matching destructor to free both 12-byte containers.
 */

#include "je_common.h"

extern int32_t g_default_94;

struct List12 {
    uint32_t data[3];
    List12();
    ~List12();
};

struct SubStruct {
    int32_t m_00;
    int32_t m_04;
    int32_t m_08;
    int32_t m_0c;
    char m_10[0x40];

    SubStruct() {
        m_00 = -1;
        m_04 = 0;
        m_08 = 0;
        m_0c = 0;
        m_10[0] = 0;
    }
};

struct BaseObj {
    int32_t m_00;
    int32_t m_04;
    int32_t m_08;
    int32_t m_0c;
    SubStruct m_10;
    int32_t m_60;
    uint8_t m_64[0x24];

    BaseObj() {
        m_00 = 0;
        m_04 = -1;
        m_08 = -1;
        m_0c = 0;
        m_60 = -1;
    }
};

struct MidBase : public BaseObj {
    List12 m_88;
    int32_t m_94;

    MidBase() {
        m_94 = g_default_94;
    }
};

struct sub_00408d30 : public MidBase {
    List12 m_98;
    SubStruct m_a4;
    uint8_t m_f4;

    sub_00408d30();
};

sub_00408d30::sub_00408d30()
{
    m_f4 = 0;
    m_00 = 4;
}
