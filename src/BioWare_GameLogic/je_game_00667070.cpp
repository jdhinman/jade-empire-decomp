// Function: je_game_00667070
// Address:  0x00667070 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:52:41.538Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667070
/*
 * Notes:
 * Subsystem & Role: Constructor for CExoInputControlState in BioWare_GameLogic.cpp (VA 0x00667070, 70 bytes, __thiscall returning this). Initializes the engine's 44-entry logical input control mapping table and clears the underlying raw input buffer before use, called from the input subsystem setup at 0x00667200.
 * 
 * Layout & Fields: The object begins with a 0x47c-byte (287 DWORDs) input state buffer at offsets 0x000..0x47b, followed by a 32-bit status/flags word at 0x47c. Offset 0x480 holds int32_t m_anControlBindings[44] (0xb0 bytes), and offset 0x530 holds int32_t m_anControlTypes[44] (0xb0 bytes, covering logical control IDs 0..43).
 * 
 * Algorithm & Side Effects: Iterates i from 0 to 43, setting each binding slot m_anControlBindings[i] to -1 (unbound) and populating m_anControlTypes[i] by calling GetControlType(i) (VA 0x0040a920, which maps each control ID to its category 0/1/3/4 or logs "Unrecognized control_id"). Afterward, it zero-fills the 0x47c-byte buffer via memset and clears m_nControlFlags at 0x47c to 0.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7) strength-reduces the loop pointer edi to &m_anControlTypes[0] (ebx+0x530), writing [edi-0xb0] for m_anControlBindings[i] and [edi] for m_anControlTypes[i], aligns the loop header with lea ecx,[ecx+0], expands memset(0x47c) into rep stosd (ecx=0x11f, eax=0), reuses eax=0 for [ebx+0x47c], and returns this in eax.
 */

#include "je_common.h"
#include <string.h>

class CExoInputControlState {
public:
    uint32_t m_aInputBuffer[287];
    uint32_t m_nControlFlags;
    int32_t  m_anControlBindings[44];
    int32_t  m_anControlTypes[44];

    CExoInputControlState();
    int32_t GetControlType(int32_t nControlId);
};

CExoInputControlState::CExoInputControlState() {
    for (int32_t i = 0; i < 44; ++i) {
        m_anControlBindings[i] = -1;
        m_anControlTypes[i] = GetControlType(i);
    }
    memset(m_aInputBuffer, 0, sizeof(m_aInputBuffer));
    m_nControlFlags = 0;
}
