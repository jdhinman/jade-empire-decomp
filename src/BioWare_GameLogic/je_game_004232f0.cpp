// Function: je_game_004232f0
// Address:  0x004232f0 (1000 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:29:41.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004232f0
/*
 * Notes:
 * CCameraTransition::StartTransition configures and begins a smooth camera transition (or immediate snap) from the current CCameraNode position to vTargetPos while attaching an observer reference to pTargetObj and computing position/look-at interpolation deltas.
 * 
 * Parameters & Struct Offsets:
 * - vTargetPos (GameVec3, by value), pParams (CCameraMoveParams*), pFallbackLookAt (GameVec3*), pCamera (CCameraNode*), pTargetObj (CGameObject*).
 * - CCameraTransition: m_pCamera10 (+0x10), m_pModeInfo (+0x28: m_nMode0 at +0x00, m_nMode1 at +0x04), m_refTarget (+0x38, CObserverNode linked into CGameObject::m_lstObservers at +0x04), m_pCamera3C (+0x3c), m_pMoveParams (+0x40), m_vTargetPos (+0x44), m_bMoving (+0x50), m_nInterpType (+0x58), m_fElapsedTime (+0x5c), m_fDuration (+0x60), m_vPosDelta (+0x64), m_vLookDelta (+0x70), m_vLookAt (+0x7c), m_fHookZOffset (+0x88), m_nFlag94 (+0x94), m_bImmediate (+0x98), m_pOwner (+0x9c).
 * - CCameraMoveParams: m_pOwner (+0x00), m_fHookZOffset (+0x10), m_fDuration (+0x14), m_nInterpType (+0x1c).
 * - CCameraOwner: m_bHasLookTarget (+0x184), m_vOffset (+0x1b8).
 * 
 * Algorithm & Edge Cases:
 * - Unregisters m_refTarget from any previous target's observer CExoArrayList and appends it to pTargetObj's list (growing via Allocate with capacity 8 or 2x).
 * - If pParams is null or VectorLengthSq(pCamera->GetPosition() - vTargetPos) < 0.0001f, snaps the camera immediately via SetPosition(vTargetPos) and clears m_bMoving, m_nFlag94, and m_bImmediate.
 * - Selects transition duration/interpolation type from pParams when m_fDuration > 0, !m_bImmediate, and m_nMode0 is 0x106e or 0x1071; otherwise defaults to 1.0f (mode 0x106f without 0x1073) or 0.3f with interp type 1. Adds m_pOwner->m_vOffset to m_vTargetPos when m_pOwner is non-null.
 * - If m_fDuration > 0, resolves look-at via pTargetObj->GetHookPosition("camerahook", &vLookAt, 0) plus m_fHookZOffset (or *pFallbackLookAt), computes m_vPosDelta and m_vLookDelta (via ComputeLookTarget + VectorSubtract when m_pOwner->m_bHasLookTarget is set, else inline subtraction), resets m_fElapsedTime = 0, and sets m_bMoving = 1; otherwise snaps directly.
 * 
 * Codegen Notes:
 * - Force-inlining CObserverNode::SetTarget and CExoArrayList::Remove plus returning temporary GameVec3 directly from inline operator+/operator- yields the exact 0x18 stack frame, dead-parameter slot reuse for vLookAt (+0x08), and both separate SetPosition epilogues across all 309 instructions.
 */

#include "je_common.h"

struct GameVec3 {
    float x, y, z;

    inline GameVec3() {}
    inline GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline GameVec3 operator+(const GameVec3& rhs) const {
        return GameVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    inline GameVec3 operator-(const GameVec3& rhs) const {
        return GameVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" float __cdecl VectorLengthSq(const GameVec3& v);
extern "C" GameVec3 __cdecl VectorSubtract(const GameVec3& a, const GameVec3& b);

template <class T>
class CExoArrayList {
public:
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);

    inline int IndexOf(T val) {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElement[i] == val) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(T val) {
        int idx = IndexOf(val);
        m_nNum--;
        for (int i = idx; i < m_nNum; ++i) {
            m_pElement[i] = m_pElement[i + 1];
        }
    }

    inline void Add(T val) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = val;
        m_nNum++;
    }
};

class CObserverNode;

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual void VFunc60() {}
    virtual void VFunc64() {}
    virtual void VFunc68() {}
    virtual void VFunc6C() {}
    virtual void VFunc70() {}
    virtual void VFunc74() {}
    virtual void VFunc78() {}
    virtual void VFunc7C() {}
    virtual void VFunc80() {}
    virtual void VFunc84() {}
    virtual void VFunc88() {}
    virtual void VFunc8C() {}
    virtual void VFunc90() {}
    virtual void VFunc94() {}
    virtual void VFunc98() {}
    virtual void VFunc9C() {}
    virtual void VFuncA0() {}
    virtual void VFuncA4() {}
    virtual void VFuncA8() {}
    virtual void VFuncAC() {}
    virtual void VFuncB0() {}
    virtual void VFuncB4() {}
    virtual void VFuncB8() {}
    virtual void VFuncBC() {}
    virtual void VFuncC0() {}
    virtual void VFuncC4() {}
    virtual void VFuncC8() {}
    virtual void VFuncCC() {}
    virtual void VFuncD0() {}
    virtual void VFuncD4() {}
    virtual void VFuncD8() {}
    virtual void VFuncDC() {}
    virtual void VFuncE0() {}
    virtual int GetHookPosition(const char* szName, GameVec3* pOutPos, int nFlag) { return 0; }

    CExoArrayList<CObserverNode*> m_lstObservers;
};

class CObserverNode {
public:
    CGameObject* m_pTarget;

    __forceinline void SetTarget(CGameObject* pNewTarget) {
        if (m_pTarget != 0) {
            m_pTarget->m_lstObservers.Remove(this);
        }
        m_pTarget = pNewTarget;
        if (m_pTarget != 0) {
            m_pTarget->m_lstObservers.Add(this);
        }
    }
};

class CCameraNode {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual void VFunc60() {}
    virtual void VFunc64() {}
    virtual void VFunc68() {}
    virtual void VFunc6C() {}
    virtual void VFunc70() {}
    virtual void VFunc74() {}
    virtual void VFunc78() {}
    virtual void VFunc7C() {}
    virtual void VFunc80() {}
    virtual void VFunc84() {}
    virtual void VFunc88() {}
    virtual void VFunc8C() {}
    virtual void VFunc90() {}
    virtual void VFunc94() {}
    virtual void VFunc98() {}
    virtual GameVec3 SetPosition(GameVec3 vPos) { return vPos; }
    virtual void VFuncA0() {}
    virtual void VFuncA4() {}
    virtual void VFuncA8() {}
    virtual GameVec3 GetPosition() { return GameVec3(0.0f, 0.0f, 0.0f); }
};

class CCameraOwner {
public:
    uint8_t m_pad00[0x184];
    int m_bHasLookTarget;
    uint8_t m_pad188[0x30];
    GameVec3 m_vOffset;

    void ComputeLookTarget(GameVec3* pInLookAt, GameVec3* pOutTarget, int nFlag);
};

struct CCameraMoveParams {
    CCameraOwner* m_pOwner;
    uint8_t m_pad04[0xc];
    float m_fHookZOffset;
    float m_fDuration;
    uint8_t m_pad18[0x4];
    int m_nInterpType;
};

struct CCameraModeInfo {
    int m_nMode0;
    int m_nMode1;
};

class CCameraTransition {
public:
    uint8_t m_pad00[0x10];
    CCameraNode* m_pCamera10;
    uint8_t m_pad14[0x14];
    CCameraModeInfo* m_pModeInfo;
    uint8_t m_pad2c[0xc];
    CObserverNode m_refTarget;
    CCameraNode* m_pCamera3C;
    CCameraMoveParams* m_pMoveParams;
    GameVec3 m_vTargetPos;
    int m_bMoving;
    uint8_t m_pad54[0x4];
    int m_nInterpType;
    float m_fElapsedTime;
    float m_fDuration;
    GameVec3 m_vPosDelta;
    GameVec3 m_vLookDelta;
    GameVec3 m_vLookAt;
    float m_fHookZOffset;
    uint8_t m_pad8c[0x8];
    int m_nFlag94;
    int m_bImmediate;
    CCameraOwner* m_pOwner;

    void StartTransition(GameVec3 vTargetPos, CCameraMoveParams* pParams, GameVec3* pFallbackLookAt, CCameraNode* pCamera, CGameObject* pTargetObj);
};

void CCameraTransition::StartTransition(GameVec3 vTargetPos, CCameraMoveParams* pParams, GameVec3* pFallbackLookAt, CCameraNode* pCamera, CGameObject* pTargetObj) {
    m_refTarget.SetTarget(pTargetObj);
    m_pCamera3C = pCamera;
    m_pCamera10 = pCamera;

    if (pParams == 0 || VectorLengthSq(pCamera->GetPosition() - vTargetPos) < 0.0001f) {
        m_pCamera3C->SetPosition(vTargetPos);
        m_bMoving = 0;
        m_nFlag94 = 0;
        m_bImmediate = 0;
        return;
    }

    m_vTargetPos = vTargetPos;
    m_pMoveParams = pParams;
    m_fHookZOffset = pParams->m_fHookZOffset;
    if (m_bImmediate != 0) {
        m_pOwner = 0;
    } else {
        m_pOwner = pParams->m_pOwner;
    }

    if (pParams->m_fDuration > 0.0f && m_bImmediate == 0 &&
        (m_pModeInfo->m_nMode0 == 0x106e || m_pModeInfo->m_nMode0 == 0x1071)) {
        m_nInterpType = pParams->m_nInterpType;
        m_fDuration = pParams->m_fDuration;
    } else {
        if (m_pModeInfo->m_nMode0 != 0x1073 && m_pModeInfo->m_nMode1 != 0x1073 &&
            (m_pModeInfo->m_nMode0 == 0x106f || m_pModeInfo->m_nMode1 == 0x106f)) {
            m_fDuration = 1.0f;
        } else {
            m_fDuration = 0.3f;
        }
        m_nInterpType = 1;
    }

    if (m_pOwner != 0) {
        m_vTargetPos = m_vTargetPos + m_pOwner->m_vOffset;
    }

    if (m_fDuration > 0.0f) {
        GameVec3 vLookAt(0.0f, 0.0f, 0.0f);
        if (m_refTarget.m_pTarget != 0) {
            m_refTarget.m_pTarget->GetHookPosition("camerahook", &vLookAt, 0);
            vLookAt.z += m_fHookZOffset;
        } else {
            vLookAt = *pFallbackLookAt;
        }

        m_vLookAt = vLookAt;
        m_vPosDelta = m_vTargetPos - m_pCamera3C->GetPosition();
        m_vLookDelta = GameVec3(0.0f, 0.0f, 0.0f);

        if (m_pOwner != 0 && m_pOwner->m_bHasLookTarget != 0) {
            m_pOwner->ComputeLookTarget(&m_vLookAt, &m_vLookDelta, 0);
            m_vLookDelta = VectorSubtract(m_vLookDelta, m_vLookAt);
        } else {
            m_vLookDelta = m_vLookAt - *pFallbackLookAt;
        }

        m_fElapsedTime = 0.0f;
        m_bMoving = 1;
    } else {
        m_pCamera3C->SetPosition(vTargetPos);
        m_bMoving = 0;
        m_nFlag94 = 0;
        m_bImmediate = 0;
    }
}
