// Function: je_crt_005043d0
// Address:  0x005043d0 (1174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:51:14.142Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005043d0
/*
 * Notes:
 * Role & Subsystem:
 * UpdateAreaEffects (VA 0x005043d0, 1,174 bytes, __cdecl) drives the per-frame tick for all active and delayed visual/audio area effects in Jade Empire (Engine_Runtime_CRT).
 * 
 * Parameters & Key Offsets:
 * - `fDeltaSeconds` (float): elapsed frame delta in seconds, converted to `int nDeltaMs = (int)(fDeltaSeconds * 1000.0f)`.
 * - Globals: `g_bAreaEffectsEnabled` (0x0075b4dc), `g_oidInvalidOwner` (0x0075b394), `g_aActiveEffects` (`CExoArrayList<CAreaEffect*>` at 0x0076cac8), `g_aDelayedEffects` (`CExoArrayList<CAreaEffect*>` at 0x0076cabc), `g_pAppManager` (0x0076c924 -> `m_pObjectTable` at +0xa0), and `g_pExoBase` (0x0076c588 -> `m_pAssertLogger` at +0x08).
 * - `CAreaEffect`: `m_nDuration` (+0x10), `m_nState` (+0x14), `m_oidOwner` (`CObjectID` at +0x18), `m_bTerminated` (+0x24), `m_bPersistent` (+0x2c), `m_bResetDuration` (+0x30), `m_pScriptEnd` (+0x38), `m_pScriptStart` (+0x3c), `m_pScriptLoop` (+0x40).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `!g_bAreaEffectsEnabled`; converts `fDeltaSeconds` to milliseconds.
 * 2. Iterates `g_aActiveEffects` with bounds-checked `CExoArrayList::operator[]` (exobase.h:0x72b). For non-persistent effects whose owner matches `g_oidInvalidOwner` and whose resolved `CGameObject` is null or not alive (vtable +0x94), sets `m_bTerminated = 1` and invokes `StopAreaEffect(pEffect, 0)` (0x00503cd0) when `nState != 5`.
 * 3. Dispatches `nState` via the 5-entry jump table at 0x005046fc (cases 1..5): state 1 advances through `SetState(2)` and `SetState(3)` (0x00502c10); state 3 ticks visuals (0x00503130) and enters state 4 when `IsPhaseComplete()` (0x00502760); state 4 ticks visuals, initializes `-1` duration via `GetDefaultDuration()` (0x00502890), decrements `m_nDuration`, and transitions to state 5 (inlined `SetState(5)` calling `UpdateParticles` 0x005026a0, `UpdateEffectAudio` 0x00502430, and either `RunScript` 0x004c4eb0 or deleting scripts via `~CEffectScript` 0x0050f7d0 + `operator delete` 0x006b2306); state 5 calls `FinishEffect()` (0x00503730) once complete.
 * 4. Iterates `g_aDelayedEffects` backwards, decrementing non-negative durations and calling `DestroyAreaEffect` (0x00504330) + `RemoveAt` (0x00471480) on expiry.
 * 5. Compacts `g_aActiveEffects` in a `while` loop, destroying any effect in state 6 without advancing the index.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 `/O2 /G7` (emitting inline `fnstcw/or ah,0xc/fldcw/fistp/fldcw` and `add`/`sub` instead of `inc`/`dec`). Placing `if (m_pScript...) pOwner->RunScript(..., 0, 0);` inside each case of the inlined `SetState(5)` switch gives constant `0` enough weight to claim `ebp` at the prologue (spilling loop index `i` to `[esp+0x18]`), and caching `CObjectTable* pTable = g_pAppManager->m_pObjectTable` reproduces the exact `mov eax, ds:...` scratch-register phase.
 */

typedef int BOOL;

struct CObjectID {
    unsigned int m_nID;

    CObjectID() {}
    CObjectID(unsigned int id) : m_nID(id) {}

    CObjectID& operator=(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
        return *this;
    }

    bool operator==(const CObjectID& rhs) const {
        return m_nID == rhs.m_nID;
    }
};

struct CExoAssertLogger {
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertLogger* m_pAssertLogger;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertLogger->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int nIndex);
};

struct CEffectScript {
    ~CEffectScript();
};

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual BOOL IsAlive();

    void RunScript(CEffectScript* pScript, int nArg1, int nArg2);
};

struct CObjectTable {
    CGameObject* GetGameObject(CObjectID* pID);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

struct CAreaEffect {
    unsigned char m_pad00[0x10];
    int m_nDuration;
    int m_nState;
    CObjectID m_oidOwner;
    unsigned char m_pad1c[0x08];
    BOOL m_bTerminated;
    unsigned char m_pad28[0x04];
    BOOL m_bPersistent;
    BOOL m_bResetDuration;
    unsigned char m_pad34[0x04];
    CEffectScript* m_pScriptEnd;
    CEffectScript* m_pScriptStart;
    CEffectScript* m_pScriptLoop;

    void SetState(int nNewState);
    void UpdateVisuals(int nDeltaMs);
    BOOL IsPhaseComplete();
    int GetDefaultDuration();
    void UpdateParticles();
    void UpdateEffectAudio();
    void FinishEffect();

    __forceinline void SetStateInlined(int nNewState) {
        if (m_nState >= 5 && nNewState == 5) {
            return;
        }
        if (m_nState != nNewState && m_bResetDuration) {
            m_nDuration = -1;
        }
        m_nState = nNewState;
        UpdateParticles();
        UpdateEffectAudio();
        CObjectTable* pTable = g_pAppManager->m_pObjectTable;
        CGameObject* pOwner = pTable->GetGameObject(&m_oidOwner);
        if (!m_bTerminated && pOwner != 0) {
            switch (m_nState) {
            case 5:
                if (m_pScriptEnd) pOwner->RunScript(m_pScriptEnd, 0, 0);
                break;
            case 4:
                if (m_pScriptLoop) pOwner->RunScript(m_pScriptLoop, 0, 0);
                break;
            case 2:
                if (m_pScriptStart) pOwner->RunScript(m_pScriptStart, 0, 0);
                break;
            }
        } else {
            if (m_pScriptEnd) {
                delete m_pScriptEnd;
                m_pScriptEnd = 0;
            }
            if (m_pScriptStart) {
                delete m_pScriptStart;
                m_pScriptStart = 0;
            }
            if (m_pScriptLoop) {
                delete m_pScriptLoop;
                m_pScriptLoop = 0;
            }
        }
    }
};

extern BOOL g_bAreaEffectsEnabled;
extern CObjectID g_oidInvalidOwner;
extern CExoArrayList<CAreaEffect*> g_aActiveEffects;
extern CExoArrayList<CAreaEffect*> g_aDelayedEffects;

extern void __cdecl StopAreaEffect(CAreaEffect* pEffect, int nImmediate);
extern void __cdecl DestroyAreaEffect(CAreaEffect* pEffect);

void __cdecl UpdateAreaEffects(float fDeltaSeconds) {
    if (!g_bAreaEffectsEnabled) {
        return;
    }

    int nDeltaMs = (int)(fDeltaSeconds * 1000.0f);

    for (int i = 0; i < g_aActiveEffects.m_nCount; ++i) {
        CAreaEffect* pEffect = g_aActiveEffects[i];
        int nState = pEffect->m_nState;

        if (!pEffect->m_bPersistent) {
            CObjectID oidOwner;
            oidOwner = pEffect->m_oidOwner;
            if (oidOwner == g_oidInvalidOwner) {
                if (!g_pAppManager->m_pObjectTable->GetGameObject(&pEffect->m_oidOwner) ||
                    !g_pAppManager->m_pObjectTable->GetGameObject(&pEffect->m_oidOwner)->IsAlive()) {
                    pEffect->m_bTerminated = 1;
                    if (nState != 5) {
                        StopAreaEffect(pEffect, 0);
                    }
                }
            }
        }

        switch (nState) {
        case 1:
            pEffect->SetState(2);
            pEffect->SetState(3);
            break;
        case 3:
            pEffect->UpdateVisuals(nDeltaMs);
            if (pEffect->IsPhaseComplete()) {
                pEffect->SetState(4);
            }
            break;
        case 4:
            pEffect->UpdateVisuals(nDeltaMs);
            if (pEffect->m_nDuration != -2) {
                if (pEffect->m_nDuration == -1) {
                    pEffect->m_nDuration = pEffect->GetDefaultDuration();
                }
                pEffect->m_nDuration -= nDeltaMs;
                if (pEffect->m_nDuration <= 0) {
                    pEffect->SetStateInlined(5);
                }
            }
            break;
        case 5:
            if (pEffect->IsPhaseComplete()) {
                pEffect->FinishEffect();
            }
            break;
        }
    }

    for (int j = g_aDelayedEffects.m_nCount - 1; j >= 0; --j) {
        CAreaEffect* pDelayed = g_aDelayedEffects[j];
        if (pDelayed->m_nDuration >= 0) {
            pDelayed->m_nDuration -= nDeltaMs;
            if (pDelayed->m_nDuration <= 0) {
                DestroyAreaEffect(pDelayed);
                g_aDelayedEffects.RemoveAt(j);
            }
        }
    }

    int k = 0;
    while (k < g_aActiveEffects.m_nCount) {
        CAreaEffect* pEffect = g_aActiveEffects[k];
        if (pEffect->m_nState == 6) {
            DestroyAreaEffect(pEffect);
        } else {
            k++;
        }
    }
}
