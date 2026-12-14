// Function: je_game_0065fc30
// Address:  0x0065fc30 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:42:08.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fc30
/*
 * Notes:
 * CResDerived::CResDerived() is the default constructor for a 0x4c-byte Aurora Engine resource class inheriting from CRes (base constructor at 0x006554a0, vftable at 0x00710da0), allocated during resource loading in 0x00640f50.
 * 
 * Struct layout and members:
 * - Base CRes (+0x00..+0x23, 0x24 bytes): initialized by calling CRes::CRes() (0x006554a0), which sets up base resource state and vftable.
 * - +0x00 (vftable*): overwritten with the derived class vtable (0x00710da0).
 * - +0x24 (int m_nState): initialized to 1 (typically an enabled/auto-request or initial format state flag).
 * - +0x28..+0x48 (9 x 32-bit fields, 36 bytes): zero-initialized to 0 (pointers, counts, and parsed resource buffers/tables).
 * 
 * Algorithm and side effects:
 * Invokes the CRes base constructor, installs the derived class vtable pointer, clears all nine 32-bit derived fields from +0x28 through +0x48 to zero, sets m_nState (+0x24) to 1, and returns this in EAX.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) preserves this in ESI across CRes::CRes(), clears EAX via xor eax, eax to zero all nine DWORDs at [esi+0x28..+0x48], then schedules the derived vtable store mov DWORD PTR [esi], <vftable> and mov DWORD PTR [esi+0x24], 1 right before mov eax, esi; pop esi; ret.
 */

#include "je_common.h"

class CRes {
public:
    CRes();
    virtual ~CRes();

    uint8_t m_pad04[0x20];
};

class CResDerived : public CRes {
public:
    CResDerived();
    virtual ~CResDerived();

    int m_nState;          // +0x24
    uint32_t m_aFields[9]; // +0x28..+0x48
};

CResDerived::CResDerived() {
    m_nState = 1;
    m_aFields[0] = 0;
    m_aFields[1] = 0;
    m_aFields[2] = 0;
    m_aFields[3] = 0;
    m_aFields[4] = 0;
    m_aFields[5] = 0;
    m_aFields[6] = 0;
    m_aFields[7] = 0;
    m_aFields[8] = 0;
}
