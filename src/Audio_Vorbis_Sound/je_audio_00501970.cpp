// Function: je_audio_00501970
// Address:  0x00501970 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:27.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00501970
/*
 * Notes:
 * Purpose: Default __thiscall constructor in Audio_Vorbis_Sound.cpp (132 bytes, 41 instructions) initializing an Audio Vorbis sound object and returning this in EAX. Struct layout and offsets: +0x00, +0x04, +0x0c, +0x10, +0x14, +0x18, +0x4c, and +0x50 are 32-bit scalar fields zero-initialized in the constructor body (+0x50 is assigned before +0x4c); +0x08 and +0x1c are 32-bit signed sentinel fields initialized to -1. +0x20 (16 bytes) and +0x30 (16 bytes) are resource reference subobjects constructed via je_res_00654d20 with trivial destructors, so neither advances the EH unwind state. +0x40 (12 bytes) and +0x54 (12 bytes) are CRT-managed subobjects constructed via je_crt_00653480 with non-trivial destructors, advancing the MSVC /EHsc unwind state from -1 to 0 (mov dword ptr [esp+0x14], edi) and then to 1 (mov byte ptr [esp+0x14], 1). +0x60 is an embedded Vorbis audio subobject constructed via je_audio_006763c0 while EH state is 1. ABI and codegen rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc), the compiler installs an fs:0 exception frame, spills this to [esp+0x8] for unwind funclets, clears EDI once to set EH state 0 and write all eight zero fields, uses 3-byte or eax,-1 to populate both -1 sentinels, and hoists reloading the previous fs:0 pointer into ECX before restoring fs:0. Edge cases: Because scalar assignments live in the constructor body after all member constructors finish, an exception in je_crt_00653480 (+0x54) or je_audio_006763c0 (+0x60) unwinds previously constructed members (+0x40, +0x54) safely. Modders hooking or extending this class must preserve the 16-byte (+0x20, +0x30) and 12-byte (+0x40, +0x54) subobject offsets and the -1 sentinel defaults at +0x08 and +0x1c.
 */

#include "je_common.h"

struct ResRefSlot {
    uint32_t data[4];
    ResRefSlot();
};

struct CrtContainer12 {
    uint32_t data[3];
    CrtContainer12();
    ~CrtContainer12();
};

struct VorbisSubObj {
    uint32_t data[1];
    VorbisSubObj();
};

struct sub_00501970 {
    uint32_t m_00;
    uint32_t m_04;
    int32_t  m_08;
    uint32_t m_0c;
    uint32_t m_10;
    uint32_t m_14;
    uint32_t m_18;
    int32_t  m_1c;
    ResRefSlot m_20;
    ResRefSlot m_30;
    CrtContainer12 m_40;
    uint32_t m_4c;
    uint32_t m_50;
    CrtContainer12 m_54;
    VorbisSubObj m_60;

    sub_00501970();
};

sub_00501970::sub_00501970() {
    m_00 = 0;
    m_04 = 0;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_50 = 0;
    m_4c = 0;
    m_08 = -1;
    m_1c = -1;
}
