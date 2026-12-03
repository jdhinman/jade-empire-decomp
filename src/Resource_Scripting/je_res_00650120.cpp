// Function: je_res_00650120
// Address:  0x00650120 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:13.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650120
/*
 * Notes:
 * Function sub_00650120 (0x00650120, 134 bytes, Resource_Scripting.cpp) is a C++ __thiscall constructor for a derived scripting/resource object whose base class constructor is je_res_006554a0 (sizeof base = 0x28, with vtable pointer at +0x00 and 9 base dwords at +0x04..+0x27). After invoking the base constructor with this in ECX, it initializes the derived object layout: +0x28 = 0x6e (110), +0x2c = 0x286 (646), +0x30 = 0x62 (98), +0x34 = 0x72c (1836), +0x38 = 0xfd4 (4052), and +0x3c = 0xfd4 (4052); fifteen zeroed 32-bit fields spanning +0x40..+0x78; an untouched 16-byte CResRef region at +0x7c..+0x8b; a zeroed byte flag at +0x8c; a 4-byte array at +0x8d..+0x90 (followed by 3 bytes of natural struct alignment padding at +0x91..+0x93) cleared via intrinsic memset(m_aBytes8D, 0, 4) which emits the unaligned mov DWORD PTR [esi+0x8d], eax under /Oi; and three zeroed 32-bit fields at +0x94..+0x9c. Under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /EHsc, the compiler hoists both constant 0 (xor eax, eax) and the repeated constant 0xfd4 (mov ecx, 0xfd4) right after the base call, emits the derived vtable store at [esi] between the zero-initialized members and body assignments, omits SEH unwind frames because the base class has no non-trivial destructor, and returns this in EAX per standard MSVC constructor ABI. Edge cases: none (unconditional initialization with no branches or null checks; callers must pass a valid 0xA0-byte object buffer in ECX).
 */

#include "je_common.h"
#include <string.h>

class CBaseScriptObj {
public:
    CBaseScriptObj();
    virtual void Destroy();
    uint32_t m_baseFields[9];
};

class sub_00650120 : public CBaseScriptObj {
public:
    uint32_t m_nVal28;
    uint32_t m_nVal2C;
    uint32_t m_nVal30;
    uint32_t m_nVal34;
    uint32_t m_nVal38;
    uint32_t m_nVal3C;
    uint32_t m_nZero40;
    uint32_t m_nZero44;
    uint32_t m_nZero48;
    uint32_t m_nZero4C;
    uint32_t m_nZero50;
    uint32_t m_nZero54;
    uint32_t m_nZero58;
    uint32_t m_nZero5C;
    uint32_t m_nZero60;
    uint32_t m_nZero64;
    uint32_t m_nZero68;
    uint32_t m_nZero6C;
    uint32_t m_nZero70;
    uint32_t m_nZero74;
    uint32_t m_nZero78;
    CResRef  m_resRef7C;
    uint8_t  m_bFlag8C;
    uint8_t  m_aBytes8D[4];
    uint32_t m_nZero94;
    uint32_t m_nZero98;
    uint32_t m_nZero9C;

    sub_00650120();
    virtual void Destroy();
};

sub_00650120::sub_00650120()
    : m_nZero40(0), m_nZero44(0), m_nZero48(0), m_nZero4C(0),
      m_nZero50(0), m_nZero54(0), m_nZero58(0), m_nZero5C(0),
      m_nZero60(0), m_nZero64(0), m_nZero68(0), m_nZero6C(0),
      m_nZero70(0), m_nZero74(0), m_nZero78(0), m_bFlag8C(0),
      m_nZero94(0), m_nZero98(0), m_nZero9C(0)
{
    m_nVal28 = 0x6e;
    m_nVal2C = 0x286;
    m_nVal30 = 0x62;
    m_nVal34 = 0x72c;
    m_nVal38 = 0xfd4;
    m_nVal3C = 0xfd4;
    memset(m_aBytes8D, 0, sizeof(m_aBytes8D));
}
