// Function: je_crt_00503480
// Address:  0x00503480 (688 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:48:31.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503480
/*
 * Notes:
 * CVisualEffectEmitter::TriggerEffects enables the emitter's audio track, iterates over its registered effect entries, tests each entry against proximity to the player character, dispatches in-range visual effects, and refreshes the emitter's active and visibility state.
 * 
 * Parameters & Key Struct Fields:
 * - this (CVisualEffectEmitter*):
 *   - +0x00: CExoArrayList<CEmitterEntry*> m_arrEntries (count at +0x00, alloc at +0x04, data pointer at +0x08). Each CEmitterEntry has m_pNode (+0x00), m_nEffectId (+0x08), and m_fRange (+0x0c).
 *   - +0x10: uint32_t m_nActiveId (compared against 0xffffffff to set m_bActive at +0x30).
 *   - +0x18: CObjectHandle m_hOwner (passed to CAreaManager::GetObjectById).
 *   - +0x2c: int m_bHasPosition (gates fallback node-position distance checks when the owner object is null).
 *   - +0x30: int m_bActive.
 *   - +0x64: CAudioTrack m_AudioTrack (enabled via SetEnabled(1)).
 * - nArg (uint32_t): context parameter forwarded to CEffectDispatcher::TriggerEffect(pEntry->m_nEffectId, nArg, 0).
 * 
 * Algorithm & Edge Cases:
 * 1. Calls m_AudioTrack.SetEnabled(1), then loops over i in [0, m_arrEntries.m_nNum) using bounds-checked CExoArrayList::operator[] (asserting at exobase.h line 0x72b on out-of-range access).
 * 2. Skips entries whose m_nEffectId == 0xffffffff. Initializes vDiff = (0,0,0) and fDist = player->GetRadius() + pEntry->m_fRange.
 * 3. If the owner object exists via GetObjectById(&m_hOwner), checks IsAlwaysTriggered() (+0x28) to bypass distance testing; otherwise, if m_fRange > 0, computes vDiff = owner->GetPosition() - player->m_vPosition (asserting at cgameobject.h line 0xe3 if GetPositionComp() is null) and adds owner->GetRadius() to fDist.
 * 4. If the owner object is null and m_fRange > 0, skips the entry unless m_bHasPosition is set, then computes vDiff = pEntry->m_pNode->GetWorldPosition() - player->m_vPosition.
 * 5. Triggers the effect when forced or when vDiff.LengthSq() < pow(fDist, 2), using MSVC 7.1's inline pow(float, int) binary exponentiation helper.
 * 6. After the loop, sets m_bActive = (m_nActiveId == 0xffffffff) and calls UpdateState(1) and RefreshVisibility().
 * 
 * Compiler Codegen Notes:
 * - Accessing g_pApp->m_pAreaMgr through an inline helper GetAreaMgr() matches the original callee-saved register coloring (ebx=this, esi=i, edi=&m_hOwner, ebp=pEntry) and exact 0x3c stack frame.
 * - Strict less-than (vDiff.LengthSq() < pow(fDist, 2)) produces fcompp + fnstsw ax + test ah, 0x5 + jp with zero extra fxch instructions.
 */

#include <math.h>
#include <stddef.h>

typedef unsigned int uint32_t;

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float LengthSq() const {
        return x * x + y * y + z * z;
    }
};

struct CObjectHandle {
    uint32_t m_nId;
    uint32_t m_nGen;
};

class CAssertHandler {
public:
    void Assert(int nLine, const char* sFile, const char* sMsg);
};

struct CExoBase {
    int m_nPad00[2];
    CAssertHandler* m_pAssert;
};

extern CExoBase* g_pExoBase;

struct CPositionComp {
    int m_nPad00;
    CVector m_vPosition;
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsAlwaysTriggered();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CPositionComp* GetPositionComp();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual float GetRadius();

    int m_nPad04[16];
    CVector m_vPosition;

    const CVector& GetPosition() {
        if (GetPositionComp() == 0) {
            g_pExoBase->m_pAssert->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have a position component!");
        }
        return GetPositionComp()->m_vPosition;
    }
};

class CAreaManager {
public:
    CGameObject* GetPlayer();
    CGameObject* GetObjectById(const CObjectHandle* pHandle);
};

class CEffectDispatcher {
public:
    void TriggerEffect(uint32_t nEffectId, uint32_t nArg, int bFlag);
};

struct CAppManager {
    int m_nPad00[40];
    CAreaManager* m_pAreaMgr;
    int m_nPadA4[8];
    CEffectDispatcher* m_pEffectMgr;
};

extern CAppManager* g_pApp;

inline CAreaManager* GetAreaMgr() {
    return g_pApp->m_pAreaMgr;
}

class CNodeObject {
public:
    virtual ~CNodeObject();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual CVector GetWorldPosition();
};

struct CEmitterEntry {
    CNodeObject* m_pNode;
    int m_nPad04;
    uint32_t m_nEffectId;
    float m_fRange;
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nAlloc;
    T* m_pData;

    T& operator[](int nIdx) {
        if (nIdx < 0 || nIdx >= m_nNum) {
            g_pExoBase->m_pAssert->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIdx];
    }
};

class CAudioTrack {
public:
    void SetEnabled(int bEnabled);
};

class CVisualEffectEmitter {
public:
    CExoArrayList<CEmitterEntry*> m_arrEntries;
    int m_nPad0C;
    uint32_t m_nActiveId;
    int m_nPad14;
    CObjectHandle m_hOwner;
    int m_nPad20[3];
    int m_bHasPosition;
    int m_bActive;
    int m_nPad34[12];
    CAudioTrack m_AudioTrack;

    void UpdateState(int bFlag);
    void RefreshVisibility();

    void TriggerEffects(uint32_t nArg);
};

void CVisualEffectEmitter::TriggerEffects(uint32_t nArg) {
    m_AudioTrack.SetEnabled(1);

    for (int i = 0; i < m_arrEntries.m_nNum; i++) {
        CEmitterEntry* pEntry = m_arrEntries[i];
        if (pEntry->m_nEffectId == 0xffffffff) {
            continue;
        }

        CVector vDiff(0.0f, 0.0f, 0.0f);
        float fDist = GetAreaMgr()->GetPlayer()->GetRadius() + pEntry->m_fRange;

        int bForce = 0;
        if (GetAreaMgr()->GetObjectById(&m_hOwner) != 0) {
            if (GetAreaMgr()->GetObjectById(&m_hOwner)->IsAlwaysTriggered() != 0) {
                bForce = 1;
            } else if (pEntry->m_fRange > 0.0f) {
                CGameObject* pPlayer = GetAreaMgr()->GetPlayer();
                CGameObject* pOwner = GetAreaMgr()->GetObjectById(&m_hOwner);
                vDiff = pOwner->GetPosition() - pPlayer->m_vPosition;
                fDist += GetAreaMgr()->GetObjectById(&m_hOwner)->GetRadius();
            }
        } else {
            if (pEntry->m_fRange > 0.0f) {
                if (m_bHasPosition == 0) {
                    continue;
                }
                CGameObject* pPlayer = GetAreaMgr()->GetPlayer();
                vDiff = pEntry->m_pNode->GetWorldPosition() - pPlayer->m_vPosition;
            }
        }

        if (bForce || vDiff.LengthSq() < pow(fDist, 2)) {
            g_pApp->m_pEffectMgr->TriggerEffect(pEntry->m_nEffectId, nArg, 0);
        }
    }

    m_bActive = (m_nActiveId == 0xffffffff);
    UpdateState(1);
    RefreshVisibility();
}
