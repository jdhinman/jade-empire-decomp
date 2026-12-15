// Function: je_game_00408e60
// Address:  0x00408e60 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:41:12.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408e60
/*
 * Notes:
 * CGameObjectState::SetDescriptor(const CGameObjectDescriptor* pDesc) (0x00408e60, 63 B) copies a four-word descriptor header and a 64-byte fixed-size character tag into an object state block in the BioWare game logic subsystem.
 * 
 * Parameters & Key Struct Offsets (`this` in ECX via `__thiscall`, 1 stack arg `ret 0x4`):
 * - `pDesc` (`[esp+0x4]`): Source `CGameObjectDescriptor*` containing four 32-bit fields at `+0x00`, `+0x04`, `+0x08`, and `+0x0c`, followed by a 64-byte character buffer (`char m_szTag[64]`) at `+0x10`.
 * - Destination fields on `this`:
 *   - `+0xa4`, `+0xa8`, `+0xac`, `+0xb0`: Four 32-bit state fields (`m_nObjectType`, `m_nSubType`, `m_nFlags`, `m_nPriority`).
 *   - `+0xb4` (`char m_szTag[64]`): 64-byte destination string buffer.
 * 
 * Algorithm & Side Effects:
 * - Copies the four 32-bit scalar fields from `pDesc+0x00..+0x0c` to `this+0xa4..+0xb0`.
 * - Calls CRT `strncpy` (0x6b2db0) with `(this + 0xb4, pDesc + 0x10, 0x40)` to copy and zero-pad up to 64 characters.
 * - Note: Like standard `strncpy`, if the source string is 64 characters or longer without a terminator, `m_szTag` will not be NUL-terminated. No null check is performed on `pDesc`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2 /Oy` uses only caller-saved registers (`eax`, `ecx`, `edx`), requiring no callee-saved spills.
 * - Interleaves the fourth field store (`mov [ecx+0xb0], edx`) with the `strncpy` argument setup (`push 0x40; add eax, 0x10; mov [ecx+0xb0], edx; push eax; add ecx, 0xb4; push ecx; call strncpy; add esp, 0xc; ret 0x4`).
 */

#include "je_common.h"
#include <string.h>

struct CGameObjectDescriptor {
    uint32_t m_nObjectType;
    uint32_t m_nSubType;
    uint32_t m_nFlags;
    uint32_t m_nPriority;
    char m_szTag[64];
};

class CGameObjectState {
public:
    uint8_t m_pad00[0xA4];
    uint32_t m_nObjectType;
    uint32_t m_nSubType;
    uint32_t m_nFlags;
    uint32_t m_nPriority;
    char m_szTag[64];

    void SetDescriptor(const CGameObjectDescriptor* pDesc);
};

void CGameObjectState::SetDescriptor(const CGameObjectDescriptor* pDesc) {
    m_nObjectType = pDesc->m_nObjectType;
    m_nSubType = pDesc->m_nSubType;
    m_nFlags = pDesc->m_nFlags;
    m_nPriority = pDesc->m_nPriority;
    strncpy(m_szTag, pDesc->m_szTag, 64);
}
