// Function: je_game_00422b90
// Address:  0x00422b90 (598 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:11:24.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422b90
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall camera target/configuration binding method (VA 0x00422B90, 598 bytes, ret 0x10, 4 stack arguments: CameraConfig *pConfig, SceneObject *pLookAt, SceneObject *pTarget, int32_t bReset). Purpose: rebinds the camera controller to a new target object, look-at object, and camera parameter block, optionally resetting camera state first when bReset != 0 (calling je_game_0041ff70). Struct layout & observer-link mechanics: detaches the previous target at offset +0x38 (je_render_005ddfe0), stores pLookAt at +0x3C, updates the tracked smart-link at +0x38 (unlinking from the old target's observer pointer array at +0x04/+0x08/+0x0C via IndexOf + RemoveAt shift-down, then appending to pTarget's observer array with doubling growth from initial capacity 8 via je_game_0041fe86), mirrors pLookAt to +0x10, and reattaches the new target (je_render_005ddf20). Configuration copy & player-state distance override: binds pConfig at +0xF4, copies fields +0x18->+0xCC, +0x24->+0x88, +0x08->+0x94, +0x0C->+0x8C (clamped to <= 2.0f), +0x10->+0x40, and zeroes +0x44. Queries g_pAppManager->m_pWorld (+0xA0) for the player creature (je_game_00424700); if non-null with flag +0x588 set and camera state [this+0x28]+0x50 == 0, sets +0x94 to 5.0f, computes height above ground as m_pLookAt->GetPosition().z - GetGroundHeight(vLookPos) (vtable +0xAC, je_game_0041eae0), clamps to <= 2.5f when HasSpecialState(0x1B, 1) (je_game_004b8200) is true, and then clamps into [1.5f, 2.0f] (note edge case: the unconditional [1.5f, 2.0f] clamp overrides the 2.5f cap). Finally queries the new target's camera hook position (vtable +0xE4) into a zeroed Vector3, copies it to +0x48..+0x50, and adds (m_fExtraHeight + m_fBaseHeight) to m_vPosition.z (+0x50). ABI/codegen rationale: 0x24 local frame holds three 12-byte Vector3 locals/temporaries (vBonePos, vLookPos, and GetPosition sret temp); splitting vLookPos into its own statement reproduces the reload of m_pLookAt across the virtual call, while __forceinline on CameraLink::SetTarget and ObserverList::Remove prevents hoisting the +0x38 load ahead of the +0x3C store.
 */

#include "je_common.h"

struct CameraLink;

struct ObserverList {
    CameraLink **m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nCapacity);

    __forceinline int32_t IndexOf(CameraLink *pItem) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == pItem) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void RemoveAt(int32_t nIndex) {
        m_nCount--;
        for (int32_t i = nIndex; i < m_nCount; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
    }

    __forceinline void Remove(CameraLink *pItem) {
        RemoveAt(IndexOf(pItem));
    }

    inline void Add(CameraLink *pItem) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount] = pItem;
        m_nCount++;
    }
};

struct SceneObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vector3 GetPosition();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void GetHookPosition(const char *szHook, Vector3 *pOutPos, int32_t nFlags);

    ObserverList m_observers;
};


struct CameraLink {
    SceneObject *m_pTarget;

    __forceinline void SetTarget(SceneObject *pNewTarget) {
        if (m_pTarget != 0) {
            m_pTarget->m_observers.Remove(this);
        }
        m_pTarget = pNewTarget;
        if (m_pTarget != 0) {
            m_pTarget->m_observers.Add(this);
        }
    }
};


struct CameraConfig {
    uint32_t m_nField00;
    uint32_t m_nField04;
    float m_fField08;
    float m_fField0C;
    float m_fField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    uint32_t m_nField24;
};

struct CameraState {
    uint8_t m_pad00[0x50];
    uint32_t m_nModeFlag;
};

struct PlayerCreature {
    uint8_t m_pad00[0x588];
    uint32_t m_nActiveFlag;

    int32_t HasSpecialState(int32_t nState, int32_t nArg);
};

struct GameWorld {
    PlayerCreature *GetPlayerCreature();
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    GameWorld *m_pWorld;
};

extern AppManager *g_pAppManager;
extern const char g_szCameraHook[];

struct CameraController {
    uint8_t m_pad00[0x10];
    SceneObject *m_pField10;
    uint8_t m_pad14[0x14];
    CameraState *m_pState;
    uint8_t m_pad2C[0x0c];
    CameraLink m_targetLink;
    SceneObject *m_pLookAt;
    float m_fBaseHeight;
    float m_fExtraHeight;
    Vector3 m_vPosition;
    uint8_t m_pad54[0x34];
    uint32_t m_nField88;
    float m_fDistance;
    uint32_t m_nField90;
    float m_fField94;
    uint8_t m_pad98[0x34];
    uint32_t m_nFieldCC;
    uint8_t m_padD0[0x24];
    CameraConfig *m_pConfig;

    void ResetCamera();
    void DetachTarget(SceneObject *pObj);
    void AttachTarget(SceneObject *pObj);
    float GetGroundHeight(const Vector3 &vPos);

    void sub_00422b90(CameraConfig *pConfig, SceneObject *pLookAt, SceneObject *pTarget, int32_t bReset);
};

void CameraController::sub_00422b90(CameraConfig *pConfig, SceneObject *pLookAt, SceneObject *pTarget, int32_t bReset) {
    if (bReset != 0) {
        ResetCamera();
    }
    DetachTarget(m_targetLink.m_pTarget);
    m_pLookAt = pLookAt;
    m_targetLink.SetTarget(pTarget);
    m_pField10 = pLookAt;
    AttachTarget(m_targetLink.m_pTarget);

    m_pConfig = pConfig;
    m_nFieldCC = pConfig->m_nField18;
    m_nField88 = pConfig->m_nField24;
    m_fField94 = pConfig->m_fField08;
    m_fDistance = pConfig->m_fField0C;
    m_fDistance = (m_fDistance < 2.0f) ? m_fDistance : 2.0f;
    m_fBaseHeight = pConfig->m_fField10;
    m_fExtraHeight = 0.0f;

    PlayerCreature *pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    if (pPlayer != 0 && pPlayer->m_nActiveFlag != 0 && m_pState->m_nModeFlag == 0) {
        m_fField94 = 5.0f;
        Vector3 vLookPos = m_pLookAt->GetPosition();
        m_fDistance = m_pLookAt->GetPosition().z - GetGroundHeight(vLookPos);
        if (pPlayer->HasSpecialState(0x1b, 1) != 0) {
            m_fDistance = (2.5f < m_fDistance) ? 2.5f : m_fDistance;
        }
        m_fDistance = (1.5f > m_fDistance) ? 1.5f : m_fDistance;
        m_fDistance = (m_fDistance < 2.0f) ? m_fDistance : 2.0f;
    }

    Vector3 vBonePos = { 0.0f, 0.0f, 0.0f };
    m_targetLink.m_pTarget->GetHookPosition(g_szCameraHook, &vBonePos, 0);
    m_vPosition = vBonePos;
    m_vPosition.z = (m_fExtraHeight + m_fBaseHeight) + m_vPosition.z;
}
