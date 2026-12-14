// Function: je_crt_005037c0
// Address:  0x005037c0 (500 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:59:34.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005037c0
/*
 * Notes:
 * StopVisualEffects terminates or transitions to fade-out all active and pending visual effects matching a given target object ID and effect type.
 * 
 * Parameters and key globals/fields:
 * - nTargetId ([esp+0x18]): 32-bit target object identifier compared against each effect's m_oidTarget (+0x18).
 * - nEffectType ([esp+0x1c]): 32-bit visual effect type identifier; returns immediately if < 0.
 * - sTag ([esp+0x20]): const CExoString& tag assigned to m_sTag (+0x44) on non-immediate transitions.
 * - bImmediate ([esp+0x24]): non-zero to destroy matching active effects immediately via CVisualEffect::Destroy (0x503730).
 * - g_aActiveEffects (0x76cac8): CExoArrayList<CVisualEffect*> of currently running effects.
 * - g_aPendingEffects (0x76cabc): CExoArrayList<CVisualEffect*> of queued effects, iterated in reverse for safe RemoveAt(i) (0x471480).
 * - CVisualEffect fields: +0x0c m_nType, +0x10 m_nDuration, +0x14 m_nState, +0x18 m_oidTarget, +0x24 m_bHidden, +0x30 m_bHasTimer, +0x38/+0x3c/+0x40 m_pEmitter5/2/4, +0x44 m_sTag, +0x50 m_nSubState.
 * 
 * Algorithm and side effects:
 * 1. Exits early if nEffectType < 0.
 * 2. Iterates g_aActiveEffects: for each effect matching nTargetId and nEffectType, calls Destroy() if bImmediate != 0; otherwise, if m_nState != 6, sets m_nSubState = 3, copies sTag into m_sTag, and if m_nState < 5, invalidates m_nDuration = -1 when m_bHasTimer != 0, sets m_nState = 5, calls UpdateVisuals() and NotifyEnd(), resolves the target CGameObject via g_pGameApp->m_pAreaManager->GetObjectById, and either attaches the emitter for state 2/4/5 (when visible and object exists) or deletes and nulls all three emitters.
 * 3. Iterates g_aPendingEffects in reverse: destroys and removes every matching queued effect.
 * 
 * Compiler codegen notes:
 * Using CObjectId::operator= with a self-assignment guard (if (this != &rhs)) scoped per loop and calling pObj->AttachEmitter directly inside each switch case triggers MSVC 7.1's shared-tail optimization and exact ebx=0 / ebp=i register allocation (158/158 instructions).
 */

struct CExoDebug {
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int nIndex);
};

struct CExoString {
    char* m_sString;
    int m_nBufferLength;

    CExoString& operator=(const CExoString& rhs);
};

struct CObjectId {
    int m_nId;

    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

struct CEffectEmitter {
    ~CEffectEmitter() throw();
};

struct CVisualEffect {
    unsigned char m_pad00[0xc];
    int m_nType;                    // +0x0c
    int m_nDuration;                // +0x10
    int m_nState;                   // +0x14
    CObjectId m_oidTarget;          // +0x18
    unsigned char m_pad1c[0x8];
    int m_bHidden;                  // +0x24
    unsigned char m_pad28[0x8];
    int m_bHasTimer;                // +0x30
    unsigned char m_pad34[0x4];
    CEffectEmitter* m_pEmitter5;    // +0x38
    CEffectEmitter* m_pEmitter2;    // +0x3c
    CEffectEmitter* m_pEmitter4;    // +0x40
    CExoString m_sTag;              // +0x44
    unsigned char m_pad4c[0x4];
    int m_nSubState;                // +0x50

    void NotifyEnd();
    void UpdateVisuals();
    void Destroy();
};

struct CGameObject {
    void AttachEmitter(CEffectEmitter* pEmitter, int a, int b);
};

struct CAreaManager {
    CGameObject* GetObjectById(CObjectId* pId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CAreaManager* m_pAreaManager;
};

extern CGameApp* g_pGameApp;
extern CExoArrayList<CVisualEffect*> g_aActiveEffects;
extern CExoArrayList<CVisualEffect*> g_aPendingEffects;

void __cdecl StopVisualEffects(int nTargetId, int nEffectType, const CExoString& sTag, int bImmediate) {
    if (nEffectType < 0) {
        return;
    }

    for (int i = 0; i < g_aActiveEffects.m_nCount; ++i) {
        CVisualEffect* pFx = g_aActiveEffects[i];
        CObjectId oid;
        oid = pFx->m_oidTarget;
        if (oid.m_nId == nTargetId && pFx->m_nType == nEffectType) {
            if (bImmediate != 0) {
                pFx->Destroy();
            } else if (pFx->m_nState != 6) {
                pFx->m_nSubState = 3;
                pFx->m_sTag = sTag;
                if (pFx->m_nState < 5) {
                    if (pFx->m_bHasTimer != 0) {
                        pFx->m_nDuration = -1;
                    }
                    pFx->m_nState = 5;
                    pFx->UpdateVisuals();
                    pFx->NotifyEnd();

                    CGameObject* pObj = g_pGameApp->m_pAreaManager->GetObjectById(&pFx->m_oidTarget);
                    if (pFx->m_bHidden == 0 && pObj != 0) {
                        switch (pFx->m_nState) {
                        case 2:
                            if (pFx->m_pEmitter2 != 0) {
                                pObj->AttachEmitter(pFx->m_pEmitter2, 0, 0);
                            }
                            break;
                        case 4:
                            if (pFx->m_pEmitter4 != 0) {
                                pObj->AttachEmitter(pFx->m_pEmitter4, 0, 0);
                            }
                            break;
                        case 5:
                            if (pFx->m_pEmitter5 != 0) {
                                pObj->AttachEmitter(pFx->m_pEmitter5, 0, 0);
                            }
                            break;
                        }
                    } else {
                        if (pFx->m_pEmitter5 != 0) {
                            delete pFx->m_pEmitter5;
                            pFx->m_pEmitter5 = 0;
                        }
                        if (pFx->m_pEmitter2 != 0) {
                            delete pFx->m_pEmitter2;
                            pFx->m_pEmitter2 = 0;
                        }
                        if (pFx->m_pEmitter4 != 0) {
                            delete pFx->m_pEmitter4;
                            pFx->m_pEmitter4 = 0;
                        }
                    }
                }
            }
        }
    }

    for (int i = g_aPendingEffects.m_nCount - 1; i >= 0; --i) {
        CVisualEffect* pFx = g_aPendingEffects[i];
        CObjectId oid;
        oid = pFx->m_oidTarget;
        if (oid.m_nId == nTargetId && pFx->m_nType == nEffectType) {
            pFx->Destroy();
            g_aPendingEffects.RemoveAt(i);
        }
    }
}
