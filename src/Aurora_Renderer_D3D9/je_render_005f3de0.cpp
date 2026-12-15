// Function: je_render_005f3de0
// Address:  0x005f3de0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:05:28.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3de0
/*
 * Notes:
 * Subsystem: Direct3D 9 Scene Renderer / Registered Item List (Aurora_Renderer_D3D9.cpp).
 * Role: CAuroraSceneRenderer::UnregisterRenderItem checks whether pItem is present in the renderer's registered item CExoArrayList at +0x868 and, if found, invokes CExoArrayList::Remove to remove it.
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x4):
 * - this (ECX): CAuroraSceneRenderer
 *   +0x868: m_aRegisteredItems (CExoArrayList<void*>):
 *     +0x00 (+0x868): m_pElement (void**)
 *     +0x04 (+0x86C): m_nNum (int)
 *     +0x08 (+0x870): m_nArraySize (int)
 * - pItem (void*): pointer to the render item to unregister.
 * 
 * Algorithm & Codegen:
 * Inlines CExoArrayList::Contains(pItem), which scans all m_nNum elements in m_pElement counting every matching entry (nCount in ESI) rather than breaking early. Under MSVC 7.1 (/O2 /G7), add ecx, 0x868 computes &m_aRegisteredItems once and preserves it in ECX for the subsequent CExoArrayList::Remove (0x005AB220) call; the loop strength-reduces to pointer increment (add edx, 4) and countdown (sub eax, 1; jne). If nCount != 0, passes &pItem (const T&) via lea eax, [esp+0x8]; push eax to Remove.
 */

#include "je_common.h"

template <typename T>
class CExoArrayList {
public:
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;

    int Contains(T elem) {
        int nCount = 0;
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElement[i] == elem) {
                nCount++;
            }
        }
        return nCount;
    }

    void Remove(const T& elem);
};

class CAuroraSceneRenderer {
public:
    uint8_t m_aPad[0x868];
    CExoArrayList<void*> m_aRegisteredItems;

    void UnregisterRenderItem(void* pItem);
};

void CAuroraSceneRenderer::UnregisterRenderItem(void* pItem) {
    if (m_aRegisteredItems.Contains(pItem)) {
        m_aRegisteredItems.Remove(pItem);
    }
}
