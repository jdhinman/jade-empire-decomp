// Function: je_crt_0040c3b0
// Address:  0x0040c3b0 (521 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:26:00.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040c3b0
/*
 * Notes:
 * Subsystem & Role:
 * CGameClientLoop::TickMainLoop (VA 0x0040c3b0, 521 bytes, __thiscall, 0 stack args) executes a single client main-loop tick: resets a per-frame flag, checks render system activity, runs three client update phases, drains the global deferred deletion queue, updates audio, effects, and the active scene target, and advances the area transition timer.
 * 
 * Struct Layouts & Key Offsets:
 * - CGameClientLoop (this in ECX):
 *   - +0x20 (float): m_fDeltaTime, frame delta time passed to the scene target and accumulated into timers.
 *   - +0x3c (int): m_nField3C, parameter forwarded to SetTransitionState (0x0040a760).
 *   - +0x4c (int): m_nField4C, cleared to 0 on entry.
 *   - +0x88 (float): m_fTransitionTimer; active when >= 0.0f and decremented by m_fDeltaTime each frame.
 *   - +0x8c (int): m_nField8C, second parameter forwarded to SetTransitionState when area check succeeds.
 *   - +0x90, +0x94 (int): parameters passed to CGameArea::CheckState (0x004ae5d0).
 *   - +0xa0 (CSubContainer*): holds CSceneTarget* at +0x124 (vtable +0x14 Update(float)).
 *   - +0xc4 (CEffectManager*): receives Update(0.0f, 0) (0x00511160) if non-null.
 * - Globals: g_aDeferredObjects (0x0076cbdc count, 0x0076cbe4 data, CExoArrayList<CDeferredObject*>), g_pAudioSystem (0x0076c92c), g_pAppManager (0x0076c924, +0xa0 CModuleManager*), g_fAreaCheckTimer (0x0076c5a8).
 * 
 * Algorithm & Side Effects:
 * 1. Clears +0x4c and returns early if IsRenderSystemActive() (0x00597c60) returns false.
 * 2. Caches pTarget = m_pSubA0->m_pTarget, calls UpdatePhaseA (0x0040a090) and UpdatePhaseB (0x0040b560).
 * 3. Loops while g_aDeferredObjects.m_nCount != 0, invoking virtual deleting destructor on index 0 and removing index 0 via DelIndex (inlining exobase.h asserts 0x72b, 0x7ee, 0x7f5).
 * 4. Calls UpdatePhaseC (0x0040c140), updates g_pAudioSystem (0x0066f940), m_pEffects (0x00511160), and pTarget->Update(m_fDeltaTime).
 * 5. When m_fTransitionTimer >= 0.0f, increments g_fAreaCheckTimer and decrements m_fTransitionTimer by m_fDeltaTime. If the active area exists (0x004246d0) and g_fAreaCheckTimer > 0.5f, queries CheckState(m_nField90, m_nField94, 0) and resets g_fAreaCheckTimer to 0.0f. Once m_fTransitionTimer < 0.0f, calls SetTransitionState(3.0f, m_nField3C, m_nField8C) if ready or SetTransitionState(-1.0f, 1, 1) otherwise.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2). Reusing nIndex directly as the shift-loop induction variable in CExoArrayList::DelIndex keeps the 0 index in esi across the 0x7ee assert, matching the 3 callee-saved registers (edi/ebx/esi) and zero stack frame.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }

    void DelIndex(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
        }
        m_nCount--;
        for (; nIndex < m_nCount; nIndex++) {
            m_pData[nIndex] = m_pData[nIndex + 1];
        }
        if (m_nCount < 0) {
            g_pExoBase->m_pDebug->Assert(0x7f5, "../commoninclude\\exobase.h", 0);
        }
    }
};

struct CDeferredObject {
    virtual ~CDeferredObject();
};

extern CExoArrayList<CDeferredObject*> g_aDeferredObjects;

struct CSceneTarget {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void Update(float fDelta); // +0x14
};

struct CSubContainer {
    unsigned char m_pad00[0x124];
    CSceneTarget* m_pTarget; // +0x124
};

struct CAudioSystem {
    void Update(CSceneTarget* pTarget, int nFlags);
};

extern CAudioSystem* g_pAudioSystem;

struct CEffectManager {
    void Update(float fDelta, int nFlags);
};

struct CGameArea {
    int CheckState(int nParam1, int nParam2, int nParam3);
};

struct CModuleManager {
    CGameArea* GetActiveArea();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModule;
    CModuleManager* GetModule() { return m_pModule; }
};

extern CAppManager* g_pAppManager;
extern float g_fAreaCheckTimer;

extern bool IsRenderSystemActive();

struct CGameClientLoop {
    unsigned char m_pad00[0x20];
    float m_fDeltaTime;         // +0x20
    unsigned char m_pad24[0x18];
    int m_nField3C;             // +0x3c
    unsigned char m_pad40[0x0c];
    int m_nField4C;             // +0x4c
    unsigned char m_pad50[0x38];
    float m_fTransitionTimer;   // +0x88
    int m_nField8C;             // +0x8c
    int m_nField90;             // +0x90
    int m_nField94;             // +0x94
    unsigned char m_pad98[0x08];
    CSubContainer* m_pSubA0;    // +0xa0
    unsigned char m_padA4[0x20];
    CEffectManager* m_pEffects; // +0xc4

    void UpdatePhaseA();
    void UpdatePhaseB();
    void UpdatePhaseC();
    void SetTransitionState(float fDuration, int nParam1, int nParam2);

    void TickMainLoop();
};

void CGameClientLoop::TickMainLoop() {
    m_nField4C = 0;
    if (!IsRenderSystemActive()) {
        return;
    }

    CSceneTarget* pTarget = m_pSubA0->m_pTarget;
    UpdatePhaseA();
    UpdatePhaseB();

    while (g_aDeferredObjects.m_nCount != 0) {
        delete g_aDeferredObjects[0];
        g_aDeferredObjects.DelIndex(0);
    }

    UpdatePhaseC();

    if (g_pAudioSystem != 0) {
        g_pAudioSystem->Update(pTarget, 0);
    }
    if (m_pEffects != 0) {
        m_pEffects->Update(0.0f, 0);
    }
    if (pTarget != 0) {
        pTarget->Update(m_fDeltaTime);
    }

    if (m_fTransitionTimer >= 0.0f) {
        int bReady = 0;
        g_fAreaCheckTimer += m_fDeltaTime;
        m_fTransitionTimer -= m_fDeltaTime;

        if (g_pAppManager->GetModule() != 0 &&
            g_pAppManager->GetModule()->GetActiveArea() != 0 &&
            g_fAreaCheckTimer > 0.5f) {
            bReady = g_pAppManager->GetModule()->GetActiveArea()->CheckState(m_nField90, m_nField94, 0);
            g_fAreaCheckTimer = 0.0f;
        }

        if (m_fTransitionTimer < 0.0f) {
            if (bReady) {
                SetTransitionState(3.0f, m_nField3C, m_nField8C);
                return;
            }
            SetTransitionState(-1.0f, 1, 1);
        }
    }
}
