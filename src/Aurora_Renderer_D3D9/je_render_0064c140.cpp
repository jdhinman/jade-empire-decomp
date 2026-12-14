// Function: je_render_0064c140
// Address:  0x0064c140 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:33:48.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064c140
/*
 * Notes:
 * CAurLightManager::DisableLight(CAurLight* pLight) is a virtual method (vtable slot at 0x0070f3b8, paired immediately after EnableLight at 0x0070f3b4 / 0x0064c100) in the Jade Empire Aurora D3D9 dynamic lighting manager.
 * 
 * Struct layout and parameters:
 * - this (ECX): CAurLightManager instance managing dynamic scene lights.
 * - +0x48 (CExoArrayList<CAurLight*> m_aLights): dynamic array of registered light pointers (m_pElements at +0x48, m_nCount at +0x4c, m_nAllocated at +0x50).
 * - +0x60 (CExoArrayList<uint8_t> m_aLightEnabled): parallel byte array of per-light active/enabled flags (m_pElements at +0x60).
 * - pLight ([esp+0x4]): pointer to the CAurLight instance to disable.
 * 
 * Algorithm and side effects:
 * Performs a linear scan over m_aLights via the inline CExoArrayList::IndexOf helper. If pLight is found at index nIndex >= 0, clears m_aLightEnabled.m_pElements[nIndex] to 0 (whereas EnableLight writes 1). If m_aLights is empty (m_nCount <= 0) or pLight is not present, returns without modifying state.
 * 
 * Compiler codegen notes:
 * Inlining IndexOf causes MSVC 7.1 (/O2 /Ob2) to fold the not-found (-1) path directly to an early epilogue (pop edi; pop esi; ret 4) while preserving the redundant test eax, eax / jl guard on the match branch before writing the flag byte.
 */

#include "je_common.h"

class CAurLight;

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    int IndexOf(T element) const {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == element) {
                return i;
            }
        }
        return -1;
    }
};

class CAurLightManager {
public:
    uint8_t m_pad00[0x48];
    CExoArrayList<CAurLight*> m_aLights;       // +0x48 (+0x48 elements, +0x4c count, +0x50 alloc)
    uint8_t m_pad54[0x0c];
    CExoArrayList<uint8_t> m_aLightEnabled;    // +0x60

    void DisableLight(CAurLight* pLight);
};

void CAurLightManager::DisableLight(CAurLight* pLight) {
    int nIndex = m_aLights.IndexOf(pLight);
    if (nIndex >= 0) {
        m_aLightEnabled.m_pElements[nIndex] = 0;
    }
}
