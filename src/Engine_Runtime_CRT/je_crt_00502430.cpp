// Function: je_crt_00502430
// Address:  0x00502430 (612 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:26:21.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502430
/*
 * Notes:
 * Role & Subsystem:
 * CAreaEffectAudioController::UpdateEffectAudio (VA 0x00502430, 612 bytes) updates owner and per-target audio emitters for an area/combat effect state machine in Jade Empire (Engine_Runtime_CRT).
 * 
 * Parameters & Key Offsets:
 * - `this` (ecx): `CAreaEffectAudioController*` containing `CExoArrayList<CSoundTargetEntry*> m_aTargets` at +0x00 (`m_nCount` +0x00, `m_nAllocated` +0x04, `m_pElements` +0x08), `m_nState` at +0x14, `m_oidOwner` at +0x18, `m_nStopMode` at +0x50, `m_sSoundRef` at +0x58, `m_Emitter` at +0x64, and `m_bMuted` at +0xc4.
 * - `CSoundTargetEntry`: `m_pObject` (`CGameObject*`) at +0x00, `m_bActive` at +0x50, `m_sSoundRef` at +0x54, `m_Emitter` at +0x60, `m_bLooping` at +0x78.
 * - `CGameObject`: virtual `GetPosition()` (`CVector` by value, vtable +0xac), virtual `IsActive()` (vtable +0xcc), `m_AudioComp` at +0x1f8.
 * - Globals: `g_pAppManager` (0x0076c924, `m_pObjectTable` at +0xa0), `g_pSoundManager` (0x0076c92c), `g_pExoBase` (0x0076c588, `m_pAssertLogger` at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `pOwner` from `g_pAppManager->m_pObjectTable->GetGameObject(&m_oidOwner)`.
 * 2. Dispatches on `m_nState` via a 5-entry jump table at 0x00502680 (cases 2, 4, 5, 6; case 3 no-op): plays sound/emitter effects on active unmuted owners for states 2, 4, 5 and stops `m_Emitter` on states 5 and 6.
 * 3. Iterates `m_aTargets` via bounds-checked `CExoArrayList::operator[]` (logging exobase.h line 0x72b on out-of-range access). For each active entry, dispatches on `m_nState` (cases 5, 4, 2) to stop emitters, update looping emitter positions, or trigger positional sounds through `g_pSoundManager`.
 * 
 * Compiler Codegen Notes:
 * Caching `CObjectTable* pTable = g_pAppManager->m_pObjectTable` reproduces the exact `mov eax, ds:...` prologue scratch-register phase and 16-byte loop alignment (`lea esp, [esp+0x0]`). MSVC 7.1 allocates four separate 12-byte stack slots (`0x30` total) for the `CVector` return values of `GetPosition()` and tail-merges the `PlaySoundAtPosition` call shared by cases 5 and 2.
 */

typedef int BOOL;

struct CVector {
    float x;
    float y;
    float z;
};

struct CObjectID {
    unsigned int m_nID;
};

struct CSoundRef {
    unsigned char m_data[0x0c];
};

struct CSoundEmitter {
    void Stop(int nFlag);
    void SetPosition(CVector vPos);
};

struct CAudioComponent {
    void PlayEffect(CSoundRef* pRef, int nMode);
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
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual CVector GetPosition();
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual BOOL IsActive();

    void PlayEmitterEffect(CSoundEmitter* pEmitter, CSoundRef* pRef, int nFlag);

    unsigned char m_pad04[0x1f4];
    CAudioComponent m_AudioComp;
};

struct CObjectTable {
    CGameObject* GetGameObject(CObjectID* pID);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

struct CSoundManager {
    void PlayPositionalSound(CSoundEmitter* pEmitter, CSoundRef* pRef, CVector vPos, int nFlag);
    void PlaySoundAtPosition(CSoundRef* pRef, CVector vPos, int nMode);
};

extern CSoundManager* g_pSoundManager;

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
};

struct CSoundTargetEntry {
    CGameObject* m_pObject;
    unsigned char m_pad04[0x4c];
    BOOL m_bActive;
    CSoundRef m_sSoundRef;
    CSoundEmitter m_Emitter;
    unsigned char m_pad61[0x17];
    BOOL m_bLooping;
};

class CAreaEffectAudioController {
public:
    void UpdateEffectAudio();

    CExoArrayList<CSoundTargetEntry*> m_aTargets;
    unsigned char m_pad0c[0x08];
    int m_nState;
    CObjectID m_oidOwner;
    unsigned char m_pad1c[0x34];
    int m_nStopMode;
    unsigned char m_pad54[0x04];
    CSoundRef m_sSoundRef;
    CSoundEmitter m_Emitter;
    unsigned char m_pad65[0x5f];
    BOOL m_bMuted;
};

void CAreaEffectAudioController::UpdateEffectAudio() {
    CObjectTable* pTable = g_pAppManager->m_pObjectTable;
    CGameObject* pOwner = pTable->GetGameObject(&m_oidOwner);

    switch (m_nState) {
    case 2:
        if (pOwner != 0 && pOwner->IsActive() && !m_bMuted) {
            pOwner->m_AudioComp.PlayEffect(&m_sSoundRef, 2);
        }
        break;
    case 4:
        if (pOwner != 0 && pOwner->IsActive() && !m_bMuted) {
            pOwner->PlayEmitterEffect(&m_Emitter, &m_sSoundRef, 1);
        }
        break;
    case 5:
        m_Emitter.Stop(1);
        if (pOwner != 0 && pOwner->IsActive() && !m_bMuted) {
            pOwner->m_AudioComp.PlayEffect(&m_sSoundRef, m_nStopMode);
        }
        break;
    case 6:
        m_Emitter.Stop(1);
        break;
    }

    for (int i = 0; i < m_aTargets.m_nCount; ++i) {
        CSoundTargetEntry* pEntry = m_aTargets[i];
        if (pEntry->m_bActive) {
            switch (m_nState) {
            case 5:
                pEntry->m_Emitter.Stop(1);
                if (!m_bMuted) {
                    g_pSoundManager->PlaySoundAtPosition(&pEntry->m_sSoundRef, pEntry->m_pObject->GetPosition(), m_nStopMode);
                }
                break;
            case 4:
                if (pEntry->m_bLooping) {
                    pEntry->m_Emitter.SetPosition(pEntry->m_pObject->GetPosition());
                } else if (!m_bMuted) {
                    g_pSoundManager->PlayPositionalSound(&pEntry->m_Emitter, &pEntry->m_sSoundRef, pEntry->m_pObject->GetPosition(), 1);
                }
                break;
            case 2:
                if (!m_bMuted) {
                    g_pSoundManager->PlaySoundAtPosition(&pEntry->m_sSoundRef, pEntry->m_pObject->GetPosition(), 2);
                }
                break;
            }
        }
    }
}
