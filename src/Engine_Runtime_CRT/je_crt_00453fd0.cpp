// Function: je_crt_00453fd0
// Address:  0x00453fd0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:36:30.032Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00453fd0
/*
 * Notes:
 * CSceneGroup::DeactivateAll (VA 0x00453fd0, 105 bytes, Engine_Runtime_CRT.cpp) disables every animation/render part owned by the scene group and notifies all registered reset listeners via a virtual callback.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CSceneGroup` containing:
 *   - `m_pParts` (+0x14, `CAnimPart**`) and `m_nNumParts` (+0x18, `int`).
 *   - `m_listeners` (+0x1C): Embedded BioWare bounds-checked pointer list (`m_nNum` at +0x1C, `m_nAlloc` at +0x20, `m_pElements` at +0x24).
 * - `CResetListener::OnReset()` (vtable +0x04): Virtual notification invoked on each listener.
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_nNumParts - 1`, invoking `m_pParts[i]->SetEnabled(0)` (0x5e1610) on each part.
 * 2. Loops `i` from `0` to `m_listeners.m_nNum - 1`, indexing through the bounds-checked `operator[]` (asserting `0 <= i < m_nNum` via `CExoDebug::Assert(0x72B, "../commoninclude\\exobase.h", 0)` at 0x6531f0) and invoking `m_listeners[i]->OnReset()`.
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 inserts 16-byte loop-entry alignment padding (`lea ecx, [ecx+0]` and `lea esp, [esp+0]`) before both loops and reuses `edi` as the loop index across both passes.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CAnimPart {
public:
    void SetEnabled(int bEnabled);
};

class CResetListener {
public:
    virtual void V00();
    virtual void OnReset();
};

class CResetListenerList {
public:
    int m_nNum;
    int m_nAlloc;
    CResetListener** m_pElements;

    CResetListener* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CSceneGroup {
public:
    unsigned char m_pad00[0x14];
    CAnimPart** m_pParts;
    int m_nNumParts;
    CResetListenerList m_listeners;

    void DeactivateAll();
};

void CSceneGroup::DeactivateAll() {
    for (int i = 0; i < m_nNumParts; i++) {
        m_pParts[i]->SetEnabled(0);
    }
    for (int i = 0; i < m_listeners.m_nNum; i++) {
        m_listeners[i]->OnReset();
    }
}
