// Function: je_crt_00503cd0
// Address:  0x00503cd0 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:50:55.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503cd0
/*
 * Notes:
 * DestroyVisualEffect (0x00503cd0, 331 bytes, __cdecl) stops or begins fading out a visual effect instance, managing immediate shutdown, untracked cleanup, emitter handoff to the target game object, or destruction of all attached emitters.
 * 
 * Parameters:
 * - pEffect (CVisualEffect*): Visual effect instance holding m_nTimerId (+0x10), m_nState (+0x14), m_targetId (+0x18), m_bNoTargetNotify (+0x24), m_bHasTimer (+0x30), and three CVisualEmitter* pointers m_pEmitterA (+0x38), m_pEmitterB (+0x3C), and m_pEmitterC (+0x40).
 * - bImmediate (int32_t): When nonzero, immediately tail-calls pEffect->StopImmediate() [0x00503730].
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pEffect is null. If bImmediate != 0, tail-calls StopImmediate().
 * 2. Searches global g_aActiveEffects (0x0076cac8: count, 0x0076cad0: elements) via CExoArrayList::Contains(pEffect). If not tracked, deletes pEffect (~CVisualEffect [0x00503c30] + operator delete [0x006b2306]) and returns.
 * 3. If m_nState == 6 or m_nState >= 5, returns early. Otherwise clears m_nTimerId = -1 if m_bHasTimer != 0, transitions m_nState = 5, and calls OnBeginFadeOut() [0x005026a0] and UpdateAttachments() [0x00502430].
 * 4. Resolves pTarget = g_pAppManager->m_pObjectTable->GetObjectById(&pEffect->m_targetId) [0x004611b0]. When m_bNoTargetNotify == 0 and pTarget != NULL, switches on m_nState (5 -> m_pEmitterA, 2 -> m_pEmitterB, 4 -> m_pEmitterC) and hands any non-null emitter to pTarget->AttachEmitter(pEmitter, 0, 0) [0x004c4eb0]. Otherwise deletes and nulls m_pEmitterA, m_pEmitterB, and m_pEmitterC via ~CVisualEmitter [0x0050f7d0] + operator delete.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 tail-calls StopImmediate(), inlines CExoArrayList::Contains, hoists mov ecx, eax for pTarget before test ecx, ecx when AttachEmitter is invoked per switch case, and tail-merges all three switch cases into a single null-check and AttachEmitter call block.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

void __cdecl operator delete(void* pMem);

struct CExoObjectId {
    uint32_t m_nId;
};

class CVisualEmitter {
public:
    ~CVisualEmitter();
};

class CGameObject {
public:
    void AttachEmitter(CVisualEmitter* pEmitter, int32_t a2, int32_t a3);
};

class CObjectTable {
public:
    CGameObject* GetObjectById(CExoObjectId* pId);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

class CVisualEffect {
public:
    uint8_t m_pad00[0x10];
    int32_t m_nTimerId;
    int32_t m_nState;
    CExoObjectId m_targetId;
    uint8_t m_pad1C[0x08];
    int32_t m_bNoTargetNotify;
    uint8_t m_pad28[0x08];
    int32_t m_bHasTimer;
    uint8_t m_pad34[0x04];
    CVisualEmitter* m_pEmitterA;
    CVisualEmitter* m_pEmitterB;
    CVisualEmitter* m_pEmitterC;

    ~CVisualEffect();
    void StopImmediate();
    void OnBeginFadeOut();
    void UpdateAttachments();
};

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    int32_t Contains(T value) const {
        int32_t nMatches = 0;
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == value) {
                ++nMatches;
            }
        }
        return nMatches;
    }
};

extern CExoArrayList<CVisualEffect*> g_aActiveEffects;

void __cdecl DestroyVisualEffect(CVisualEffect* pEffect, int32_t bImmediate) {
    if (!pEffect) {
        return;
    }

    if (bImmediate) {
        pEffect->StopImmediate();
        return;
    }

    if (g_aActiveEffects.Contains(pEffect)) {
        if (pEffect->m_nState == 6 || pEffect->m_nState >= 5) {
            return;
        }

        if (pEffect->m_bHasTimer != 0) {
            pEffect->m_nTimerId = -1;
        }

        pEffect->m_nState = 5;
        pEffect->OnBeginFadeOut();
        pEffect->UpdateAttachments();

        CObjectTable* pTable = g_pAppManager->m_pObjectTable;
        CGameObject* pTarget = pTable->GetObjectById(&pEffect->m_targetId);
        if (pEffect->m_bNoTargetNotify == 0 && pTarget != 0) {
            switch (pEffect->m_nState) {
                case 5:
                    if (pEffect->m_pEmitterA) {
                        pTarget->AttachEmitter(pEffect->m_pEmitterA, 0, 0);
                    }
                    break;
                case 2:
                    if (pEffect->m_pEmitterB) {
                        pTarget->AttachEmitter(pEffect->m_pEmitterB, 0, 0);
                    }
                    break;
                case 4:
                    if (pEffect->m_pEmitterC) {
                        pTarget->AttachEmitter(pEffect->m_pEmitterC, 0, 0);
                    }
                    break;
            }
        } else {
            if (pEffect->m_pEmitterA) {
                delete pEffect->m_pEmitterA;
                pEffect->m_pEmitterA = 0;
            }
            if (pEffect->m_pEmitterB) {
                delete pEffect->m_pEmitterB;
                pEffect->m_pEmitterB = 0;
            }
            if (pEffect->m_pEmitterC) {
                delete pEffect->m_pEmitterC;
                pEffect->m_pEmitterC = 0;
            }
        }
    } else {
        delete pEffect;
    }
}
