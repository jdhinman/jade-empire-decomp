// Function: je_crt_004265f0
// Address:  0x004265f0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:26:56.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004265f0
/*
 * Notes:
 * CAuroraObjectContainer::GetElementAt (0x004265f0) performs a bounds-checked indexed lookup into an embedded 16-byte-element dynamic array (CExoArrayList layout) at offset +0x10A0 of its owning engine object.
 * 
 * Subsystem & Layout:
 * Part of the Aurora engine runtime container layer (called from 0x0055b460). The owning object embeds a CExoArrayList of 16-byte entries starting at +0x10A0:
 * - +0x10A0 m_nNumElements (int32_t): active element count
 * - +0x10A4 m_nArraySize (int32_t): allocated capacity
 * - +0x10A8 m_pElements (CExoArrayEntry16*): contiguous array of 16-byte records
 * 
 * Globals & Callees:
 * - g_pExoBase (0x0076c588): global CExoBase singleton; m_pExoDebug at +0x08
 * - CExoDebug::Assert (0x006531f0): __thiscall assertion handler invoked with line 0x72B (1835), source path "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", and NULL message.
 * 
 * Parameters & Return:
 * - this (ECX): owning CAuroraObjectContainer*
 * - nIndex ([esp+0x4], __thiscall, ret 0x4): signed 32-bit element index
 * - Returns CExoArrayEntry16* (EAX): pointer to &m_pElements[nIndex].
 * 
 * Algorithm & Edge Cases:
 * Validates 0 <= nIndex < m_nNumElements; if out of bounds, triggers CExoDebug::Assert before continuing to compute m_pElements + (nIndex << 4). Note that assertion failure does not clamp or abort execution in release builds unless Assert terminates, so out-of-range indices will still return an offset pointer.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) saves nIndex in EDI and this in ESI, short-circuits the two signed bounds checks (test edi, edi / jl and cmp edi, [esi+0x10a0] / jl), and scales the 16-byte element stride via shl eax, 4 before adding [esi+0x10a8].
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFileName, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoArrayEntry16 {
    uint32_t m_data[4];
};

class CAuroraObjectContainer {
public:
    uint8_t m_pad0000[0x10a0];
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    CExoArrayEntry16* m_pElements;

    CExoArrayEntry16* GetElementAt(int32_t nIndex);
};

CExoArrayEntry16* CAuroraObjectContainer::GetElementAt(int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNumElements) {
        g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return &m_pElements[nIndex];
}
