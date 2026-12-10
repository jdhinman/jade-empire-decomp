// Function: je_game_00689440
// Address:  0x00689440 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:54:17.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689440
/*
 * Notes:
 * Validates and stores a three-component object identifier (for example a resource, script or object handle triple) on a game-logic object. Inputs are a pointer to a struct of three 32-bit signed ids; output is the object's id array at offsets +0x27c, +0x280 and +0x284, a valid-id count at +0x288 and a state word at +0xec. Any id equal to -1 is treated as invalid and excluded from the count; the state is 0 when the count is positive and -1 when no id is valid. The count is reset before the stores, and each store is immediately tested, so the counter is the only thing that distinguishes the branches; the final state is derived from the count rather than from a separate flag. All three ids are stored unconditionally, so invalid values remain in the array even though they are not counted. The single call site is the caller at 0x006857a0, which passes the id struct on the stack (__thiscall, one stack argument, ret 4).
 */

#include "je_common.h"

struct CObjectId {
    int n[3];
};

class CThing {
public:
    unsigned char m_pad00[0xec];
    int m_nState;                 // +0xec
    unsigned char m_padF0[0x18c];
    int m_aIds[3];                // +0x27c
    int m_nCount;                 // +0x288

    void SetIds(const CObjectId* pId);
};

void CThing::SetIds(const CObjectId* pId)
{
    m_nCount = 0;
    for (int i = 0; i < 3; i++) {
        m_aIds[i] = pId->n[i];
        if (m_aIds[i] != -1)
            m_nCount++;
    }
    m_nState = m_nCount > 0 ? 0 : -1;
}
