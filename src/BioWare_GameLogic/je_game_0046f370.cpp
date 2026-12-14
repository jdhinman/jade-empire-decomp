// Function: je_game_0046f370
// Address:  0x0046f370 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:26:42.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f370
/*
 * Notes:
 * Typed object-ID getter CScriptVariant::GetObjectId(CExoObjectId& oidOut) const in BioWare_GameLogic.cpp at VA 0x0046F370 (40 bytes).
 * 
 * Role & Subsystem:
 * Extracts an Aurora Engine object identifier (CExoObjectId) from a tagged script/gameplay variant record (called from BioWare game-logic and scripting sites including 0x00436A40, 0x004709C0, 0x004BC7F0, and 0x004E8050). If the variant does not currently hold an object ID (type tag != 2), it falls back to the global sentinel `g_oidInvalid` (OBJECT_INVALID = 0xFFFFFFFF at 0x0075B394).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): pointer to a tagged CScriptVariant:
 *   - `+0x00` (CExoObjectId m_oidValue): 32-bit object identifier payload.
 *   - `+0x04` (uint16_t m_nType): 16-bit variant type discriminant (2 = object ID).
 * - `oidOut` ([esp+0x4], cleaned via `ret 0x4`): output reference receiving the extracted CExoObjectId.
 * 
 * Algorithm & Side Effects:
 * Compares `this->m_nType` at `[ecx+0x04]` against `2` while loading `&oidOut` into EAX.
 * - If `m_nType == 2`, assigns `oidOut = m_oidValue` using `CExoObjectId::operator=`, whose inlined self-assignment guard checks `if (&oidOut != &m_oidValue)` (`cmp eax, ecx`) before copying the 32-bit ID and returning with `ret 0x4`.
 * - Otherwise, assigns `oidOut = g_oidInvalid`, checking `if (&oidOut != &g_oidInvalid)` (`cmp eax, 0x0075B394`) before loading `0xFFFFFFFF` from `0x0075B394` into `[eax]` and returning with `ret 0x4`.
 * 
 * Edge Cases & Codegen Notes:
 * - Safely handles aliasing when `oidOut` refers to `this->m_oidValue` or `g_oidInvalid` due to the inlined self-assignment guard in `CExoObjectId::operator=`.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), using no stack frame or callee-saved registers and sharing the trailing `ret 0x4` for both early-exit self-assignment paths.
 */

#include "je_common.h"

struct CExoObjectId {
    uint32_t m_nId;

    CExoObjectId& operator=(const CExoObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

extern CExoObjectId g_oidInvalid;

class CScriptVariant {
public:
    CExoObjectId m_oidValue;
    uint16_t m_nType;

    void GetObjectId(CExoObjectId& oidOut) const;
};

void CScriptVariant::GetObjectId(CExoObjectId& oidOut) const {
    if (m_nType == 2) {
        oidOut = m_oidValue;
    } else {
        oidOut = g_oidInvalid;
    }
}
