// Function: je_crt_005039c0
// Address:  0x005039c0 (362 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:44:44.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005039c0
/*
 * Notes:
 * Role & Subsystem:
 * StopVisualEffectsByOwner is a client visual-effects manager routine in the Aurora Engine runtime (Engine_Runtime_CRT / visual effect lifecycle) that terminates or transitions all active visual effect entries belonging to a specific game object and matching a given visual effect ID.
 * 
 * Parameters & Key Struct Layout:
 * - oidOwner (CObjectId, 4 bytes, by value): Owner game object identifier compared against each CVisualEffectEntry::m_oidOwner (+0x18).
 * - nEffectId (int): Visual effect template/instance identifier compared against CVisualEffectEntry::m_nEffectId (+0x0c); values < 0 trigger an immediate early return.
 * - bImmediate (int): Non-zero stops the entry abruptly via StopImmediate(); zero transitions active entries gracefully into the end phase.
 * - Global g_aActiveVisualEffects (CExoArrayList<CVisualEffectEntry*>): Dynamic array of active entries indexed via operator[] with bounds assertion at exobase.h:1835.
 * - CVisualEffectEntry fields: +0x0c m_nEffectId, +0x10 m_nDuration, +0x14 m_nState, +0x18 m_oidOwner, +0x24 m_bDetached, +0x30 m_bLooping, +0x38 m_pVfxEnd, +0x3c m_pVfxStart, +0x40 m_pVfxLoop.
 * 
 * Algorithm & Side Effects:
 * Iterates linearly over g_aActiveVisualEffects. For each entry whose owner ID and effect ID match:
 * 1. If bImmediate is non-zero, invokes pEntry->StopImmediate().
 * 2. Otherwise, if m_nState != 6 and m_nState < 5, sets m_nDuration = -1 when m_bLooping is non-zero, advances m_nState to 5 (end phase), and calls StopAudio() and StopParticles().
 * 3. Looks up the owner object via g_pAppManager->m_pClientApp->FindObject(&pEntry->m_oidOwner).
 * 4. If the entry is still attached (m_bDetached == 0) and the owner object exists, dispatches on m_nState (cases 2, 4, 5) and attaches the corresponding CVisualEffect (m_pVfxStart, m_pVfxLoop, or m_pVfxEnd) to the owner via AttachVisualEffect(pVfx, 0, 0) when non-null.
 * 5. Otherwise (detached or missing owner), destroys and nulls out all three phase effect pointers (m_pVfxEnd, m_pVfxStart, m_pVfxLoop) via ~CVisualEffect() and operator delete.
 * 
 * Compiler Codegen Details:
 * CObjectId defines a self-checking copy constructor, producing the non-POD pass-by-value/return-by-value copy pattern from GetOwnerId(). Placing the null-check and AttachVisualEffect(pVfx, 0, 0) call directly inside each switch case (2, 4, 5) causes MSVC 7.1 (/O2) to tail-merge the shared null-check and call sequence, hoist pObj into ecx immediately after FindObject, and allocate eax for the cascading sub-based switch dispatch on m_nState.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

class CObjectId {
public:
    unsigned long m_nId;

    CObjectId() : m_nId(0x7f000000) {}
    CObjectId(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
    bool operator==(const CObjectId& rhs) const {
        return m_nId == rhs.m_nId;
    }
};

class CVisualEffect {
public:
    ~CVisualEffect();
};

class CGameObject {
public:
    void AttachVisualEffect(CVisualEffect* pVfx, int nArg2, int nArg3);
};

class CClientExoApp {
public:
    CGameObject* FindObject(const CObjectId* pOid);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientApp;
};

extern CAppManager* g_pAppManager;

class CVisualEffectEntry {
public:
    int m_nPad0[3];
    int m_nEffectId;
    int m_nDuration;
    int m_nState;
    CObjectId m_oidOwner;
    int m_nPad1C[2];
    int m_bDetached;
    int m_nPad28[2];
    int m_bLooping;
    int m_nPad34;
    CVisualEffect* m_pVfxEnd;
    CVisualEffect* m_pVfxStart;
    CVisualEffect* m_pVfxLoop;

    CObjectId GetOwnerId() {
        return m_oidOwner;
    }
    void StopImmediate();
    void StopAudio();
    void StopParticles();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern CExoArrayList<CVisualEffectEntry*> g_aActiveVisualEffects;

void __cdecl StopVisualEffectsByOwner(CObjectId oidOwner, int nEffectId, int bImmediate) {
    if (nEffectId < 0) {
        return;
    }

    for (int i = 0; i < g_aActiveVisualEffects.m_nNum; ++i) {
        CVisualEffectEntry* pEntry = g_aActiveVisualEffects[i];
        if (pEntry->GetOwnerId() == oidOwner && pEntry->m_nEffectId == nEffectId) {
            if (bImmediate != 0) {
                pEntry->StopImmediate();
            } else if (pEntry->m_nState != 6 && pEntry->m_nState < 5) {
                if (pEntry->m_bLooping != 0) {
                    pEntry->m_nDuration = -1;
                }
                pEntry->m_nState = 5;
                pEntry->StopAudio();
                pEntry->StopParticles();

                CGameObject* pObj = g_pAppManager->m_pClientApp->FindObject(&pEntry->m_oidOwner);
                if (pEntry->m_bDetached == 0 && pObj != 0) {
                    switch (pEntry->m_nState) {
                    case 2:
                        if (pEntry->m_pVfxStart != 0) {
                            pObj->AttachVisualEffect(pEntry->m_pVfxStart, 0, 0);
                        }
                        break;
                    case 4:
                        if (pEntry->m_pVfxLoop != 0) {
                            pObj->AttachVisualEffect(pEntry->m_pVfxLoop, 0, 0);
                        }
                        break;
                    case 5:
                        if (pEntry->m_pVfxEnd != 0) {
                            pObj->AttachVisualEffect(pEntry->m_pVfxEnd, 0, 0);
                        }
                        break;
                    }
                } else {
                    if (pEntry->m_pVfxEnd != 0) {
                        delete pEntry->m_pVfxEnd;
                        pEntry->m_pVfxEnd = 0;
                    }
                    if (pEntry->m_pVfxStart != 0) {
                        delete pEntry->m_pVfxStart;
                        pEntry->m_pVfxStart = 0;
                    }
                    if (pEntry->m_pVfxLoop != 0) {
                        delete pEntry->m_pVfxLoop;
                        pEntry->m_pVfxLoop = 0;
                    }
                }
            }
        }
    }
}
