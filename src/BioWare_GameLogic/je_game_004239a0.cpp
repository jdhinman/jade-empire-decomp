// Function: je_game_004239a0
// Address:  0x004239a0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:00:46.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004239a0
/*
 * Notes:
 * CResGFF::WriteFieldCResRefIfNotDefault (VA 0x004239A0, 57 bytes, BioWare_GameLogic.cpp) is a GFF serialization helper that omits writing a 16-byte resource reference (`CResRef`) field when its value equals the supplied default, reducing saved-game and blueprint file size.
 * 
 * Parameters & Types:
 * - `this` (`CResGFF*`, ECX): Target GFF writer instance.
 * - `pStruct` (`CResStruct*`, `[esp+4]`): Destination GFF structure handle.
 * - `cValue` (`const CExoResRef&`, `[esp+8]`): 16-byte resource reference value to serialize.
 * - `szFieldID` (`const char*`, `[esp+0xC]`): Null-terminated GFF field label.
 * - `cDefault` (`const CExoResRef&`, `[esp+0x10]`): Default resource reference to compare against.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `cValue == cDefault` via `CExoResRef::operator==` (VA 0x00654F60, a 4-dword `repz cmps` equality check returning `0` or `1`).
 * 2. If equal, skips serialization and returns `1` (TRUE / success) without mutating the GFF structure.
 * 3. Otherwise calls `CResGFF::WriteFieldCResRef(pStruct, cValue, szFieldID)` (VA 0x00652760) and returns its status code directly.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` saves `this` in `esi` and `&cValue` in `edi`, loads `&cDefault` before pushing callee-saved registers, and emits an inline early-return epilogue (`pop edi; mov eax, 1; pop esi; ret 0x10`) for the default-match fast path.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nIndex;
};

class CExoResRef {
public:
    char m_resRef[16];
    int32_t operator==(const CExoResRef& cOther) const;
};

class CResGFF {
public:
    int32_t WriteFieldCResRef(CResStruct* pStruct, const CExoResRef& cValue, const char* szFieldID);
    int32_t WriteFieldCResRefIfNotDefault(
        CResStruct* pStruct,
        const CExoResRef& cValue,
        const char* szFieldID,
        const CExoResRef& cDefault);
};

int32_t CResGFF::WriteFieldCResRefIfNotDefault(
    CResStruct* pStruct,
    const CExoResRef& cValue,
    const char* szFieldID,
    const CExoResRef& cDefault) {
    if (cValue == cDefault) {
        return 1;
    }
    return WriteFieldCResRef(pStruct, cValue, szFieldID);
}
