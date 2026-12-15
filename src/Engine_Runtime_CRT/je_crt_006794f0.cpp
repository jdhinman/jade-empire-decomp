// Function: je_crt_006794f0
// Address:  0x006794f0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:42:21.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006794f0
/*
 * Notes:
 * CSoundObject::SetParameterInt(int32_t nParamIndex, int32_t nValue) writes a 32-bit parameter value into the indexed parameter slot of a sound object's active instance data (Engine_Runtime_CRT.cpp, VA 0x006794f0, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CSoundObject` handle wrapper:
 *   - `+0x08` (`CSoundInstanceData* m_pInstanceData`): active sound instance data block (may be NULL when no sound is loaded/active).
 * - `CSoundInstanceData`:
 *   - `+0x38` (`CExoArrayList<CSoundParamSlot*> m_aParams`): Aurora dynamic array of parameter slot pointers (`+0x38` `int32_t m_nNum`, `+0x3c` `int32_t m_nArraySize`, `+0x40` `CSoundParamSlot** m_pElement`).
 * - `CSoundParamSlot`:
 *   - `+0x00` (`int32_t* m_pValue`): pointer to the bound 32-bit runtime parameter storage.
 * - `nParamIndex` (`[esp+0x4]`, `int32_t`): zero-based parameter slot index.
 * - `nValue` (`[esp+0x8]`, `int32_t`): 32-bit value to store.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pInstanceData != NULL`; if NULL, skips straight to returning `1`.
 * 2. Indexes `m_pInstanceData->m_aParams[nParamIndex]` via `CExoArrayList::operator[]`, asserting `0 <= nParamIndex < m_nNum` through `g_pExoBase->m_pcExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` (VA 0x006531f0) if out of range.
 * 3. Dereferences `pSlot->m_pValue`; if non-NULL, stores `nValue` at `*pSlot->m_pValue`.
 * 4. Always returns `1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` keeps `m_pInstanceData` in `esi` and `nParamIndex` in `edi`. Storing the array lookup in `CSoundParamSlot* pSlot` before testing `pSlot->m_pValue` aligns the scratch register phase so `eax` holds both `pSlot` and `pSlot->m_pValue` and `edx` transfers `nValue`, matching all 27 instructions verbatim.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElement;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pcExoDebug->Assert(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElement[nIndex];
    }
};

struct CSoundParamSlot {
    int32_t* m_pValue;
};

struct CSoundInstanceData {
    unsigned char m_pad00[0x38];
    CExoArrayList<CSoundParamSlot*> m_aParams;
};

class CSoundObject {
public:
    unsigned char m_pad00[0x8];
    CSoundInstanceData* m_pInstanceData;

    int32_t SetParameterInt(int32_t nParamIndex, int32_t nValue);
};

int32_t CSoundObject::SetParameterInt(int32_t nParamIndex, int32_t nValue) {
    if (m_pInstanceData != 0) {
        CSoundParamSlot* pSlot = m_pInstanceData->m_aParams[nParamIndex];
        if (pSlot->m_pValue != 0) {
            *(pSlot->m_pValue) = nValue;
        }
    }
    return 1;
}
