// Function: je_ui_00527980
// Address:  0x00527980 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:36:57.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527980
/*
 * Notes:
 * CGuiMenuManager::FindLookupIndex (0x00527980) performs a linear search over an 8-entry global GUI lookup table starting at 0x0076cb78 to find the index whose CExoString key matches the input string.
 * 
 * Subsystem & Data Layout:
 * Part of the Aurora GUI menu subsystem (UI_GUI_Menus.cpp), called from 0x005279c0 and 0x00527bd0. The global table g_aGuiLookupTable spans 0x0076cb78..0x0076cbd8 (96 bytes = 8 entries of 12 bytes each):
 * - +0x00 m_sKey (CExoString, 8 bytes): key string compared via CExoString::operator== (0x00653860)
 * - +0x08 m_nValue (int32_t, 4 bytes): associated entry payload
 * 
 * Parameters & Return:
 * - this (ECX): unused (standard __thiscall / __stdcall 1-arg ABI, ret 0x4)
 * - sKey ([esp+0x4]): const CExoString& key string to search for
 * - Returns int32_t (EAX): zero-based index in [0, 7] of the first matching entry, or -1 if no entry matches.
 * 
 * Algorithm & Edge Cases:
 * Iterates i from 0 to 7 sequentially, invoking sKey == g_aGuiLookupTable[i].m_sKey and breaking on the first match. Comparison semantics (case sensitivity and empty-string handling) follow CExoString::operator== at 0x00653860.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2 /G7) initializes nResult = -1 in EBP before the loop, strength-reduces table indexing into an ESI pointer stepping by 0xC against end address 0x0076cbd8, uses add edi, 1 (Pentium 4 tuning), and splits the early-break path (returning EDI) from the loop-fallthrough epilogue (returning EBP).
 */

#include "je_common.h"

struct CGuiString : public CExoString {
    int32_t operator==(const CGuiString& rhs) const;
};

struct CGuiLookupEntry {
    CGuiString m_sKey;
    int32_t m_nValue;
};

extern CGuiLookupEntry g_aGuiLookupTable[8];

class CGuiMenuManager {
public:
    int32_t FindLookupIndex(const CGuiString& sKey);
};

int32_t CGuiMenuManager::FindLookupIndex(const CGuiString& sKey) {
    int32_t nResult = -1;
    for (int32_t i = 0; i < 8; ++i) {
        if (sKey == g_aGuiLookupTable[i].m_sKey) {
            nResult = i;
            break;
        }
    }
    return nResult;
}
