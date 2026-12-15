// Function: je_game_00680d70
// Address:  0x00680d70 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:20:03.051Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00680d70
/*
 * Notes:
 * CGameResourceStream::CGameResourceStream is a derived polymorphic class constructor in BioWare_GameLogic.cpp that constructs its 0x28-byte resource base class, zero-initializes 13 derived 32-bit fields spanning offsets +0x28 through +0x58, and installs the derived vtable pointer.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 0 stack parameters, returns `this` in EAX).
 * - `CResourceObjectBase`: polymorphic base class of total size `0x28` bytes (4-byte vtable pointer at `+0x00` plus `0x24` bytes of base state).
 * - `CGameResourceStream`: total size `0x5C` bytes, adding 13 32-bit fields from `+0x28` through `+0x58`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `this` in `esi` and invokes the base class constructor `CResourceObjectBase::CResourceObjectBase()`.
 * 2. Loads `0` into `eax` (`xor eax, eax`) and clears fields `+0x4C..+0x58` (four dwords) followed by `+0x28..+0x48` (nine dwords).
 * 3. Writes the `CGameResourceStream` vtable pointer to `[esi+0x00]` and returns `this` (`mov eax, esi`).
 * 
 * Edge Cases & Codegen:
 * - Declaring the base constructor `throw()` under MSVC 7.1 `/EHsc /O2` suppresses the SEH unwind frame (`fs:[0]`), and `/O2` schedules the vtable store after the zero-initialization stores since none of the field writes alias `[esi+0x00]`.
 */

#include "je_common.h"

struct CResourceObjectBase {
    uint8_t m_baseData[0x24];

    CResourceObjectBase() throw();
    virtual ~CResourceObjectBase();
};

struct CGameResourceStream : public CResourceObjectBase {
    uint32_t m_nField28;
    uint32_t m_nField2C;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;
    uint32_t m_nField44;
    uint32_t m_nField48;
    uint32_t m_nField4C;
    uint32_t m_nField50;
    uint32_t m_nField54;
    uint32_t m_nField58;

    CGameResourceStream();
    virtual ~CGameResourceStream();
};

CGameResourceStream::CGameResourceStream() {
    m_nField4C = 0;
    m_nField50 = 0;
    m_nField54 = 0;
    m_nField58 = 0;
    m_nField28 = 0;
    m_nField2C = 0;
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField3C = 0;
    m_nField40 = 0;
    m_nField44 = 0;
    m_nField48 = 0;
}
