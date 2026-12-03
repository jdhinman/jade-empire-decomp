// Function: je_game_00413610
// Address:  0x00413610 (616 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:50.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00413610
/*
 * Notes:
 * Purpose: AreaVisibilityController::sub_00413610 restores visual fade levels for active area entries and room objects in Jade Empire after resetting the controller's fade state. Phase 1 extracts the active area index from AppManager::m_pWorldManager (+0xa0) via WorldManager::GetCurrentContext()->m_objId (+0x08) using the masked bit-shift decoding helper, calls ResetFadeState() on this (ECX), and iterates type-9 AreaEntry objects via GetNextAreaEntry. For each entry whose GameObject (vtable +0x3c) has a VisualComponent (vtable +0xcc) with channel 0xff present (vtable +0x0c), it fades that visual back to GameObject::m_fBaseAlpha (+0x59c) over 1.0s (VisualComponent::SetFade at vtable +0x7c). Phase 2 fetches the current Area, loops over RoomList (+0x550, count at +0x00) and each non-null Room's ObjectIdList (+0x1b8, count at +0x28), resolves each ObjectId via WorldManager::GetObjectById, and restores fade to (1.0f, 1.0f) when the object is visible (vtable +0x94), lacks state flags 9 and 8, has a valid visual and channel 0xff node, has m_fCurrentAlpha (+0x790) equal to 1.0f, satisfies GetTargetAlpha() (vtable +0xdc) >= 1.0f or CanRestoreFade(), and currently has GetCurrentFade() (VisualNode vtable +0x118) < 1.0f. ABI & Codegen: Non-static __thiscall member (ECX = this, 0 stack args, 0x18-byte frame, plain ret). Using VisualComponent* pVis with an inline GameObject::GetBaseAlpha() accessor avoids both MSVC 13.10's float local stack spill ([esp+0x1c]) and premature vtable pre-loading before the second GetObject() call, matching all 189 instructions and loop alignment padding (lea esp, [esp+0x0]). Edge cases: Null AreaEntry terminates Phase 1 immediately; empty RoomList (count <= 0), null Room pointers, empty ObjectIdList (count <= 0), null GameObject or VisualComponent/VisualNode pointers, and objects with state flags 8 or 9 are safely skipped.
 */

#include "je_common.h"

extern uint32_t g_nIdFlagMask;
extern uint32_t g_nIdHighMask;
extern uint32_t g_nIdHighShift;
extern uint32_t g_nIdLowMask;
extern uint32_t g_nIdLowShift;
extern uint32_t g_nInvalidObjectId;

struct ObjectId {
    uint32_t m_nId;
    ObjectId() : m_nId(g_nInvalidObjectId) {}
    uint32_t GetAreaIndex() const {
        uint32_t id = m_nId;
        uint32_t shift;
        if (id & g_nIdFlagMask) {
            id &= g_nIdHighMask;
            shift = g_nIdHighShift;
        } else {
            id &= g_nIdLowMask;
            shift = g_nIdLowShift;
        }
        return id >> shift;
    }
};

struct CurrentContext {
    uint32_t pad00[2];
    ObjectId m_objId;
};

struct VisualNode {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0(); virtual void vfn_e4(); virtual void vfn_e8(); virtual void vfn_ec();
    virtual void vfn_f0(); virtual void vfn_f4(); virtual void vfn_f8(); virtual void vfn_fc();
    virtual void vfn_100(); virtual void vfn_104(); virtual void vfn_108(); virtual void vfn_10c();
    virtual void vfn_110(); virtual void vfn_114();
    virtual float GetCurrentFade();
};

struct VisualComponent {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08();
    virtual VisualNode* GetNode(int32_t channel);
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78();
    virtual void SetFade(float targetAlpha, float duration);
};

struct GameObject {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90();
    virtual int32_t IsVisible();
    virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8();
    virtual VisualComponent* GetVisual();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8();
    virtual float GetTargetAlpha();

    uint8_t m_pad04[0x598];
    float m_fBaseAlpha;
    uint8_t m_pad5a0[0x1f0];
    float m_fCurrentAlpha;

    float GetBaseAlpha() const { return m_fBaseAlpha; }
    int32_t HasState(int32_t state);
    int32_t CanRestoreFade();
};

struct AreaEntry {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38();
    virtual GameObject* GetObject();
};

struct ObjectIdList {
    uint8_t m_pad00[0x28];
    int32_t m_nCount;
    ObjectId GetAt(int32_t index);
};

struct Room {
    uint8_t m_pad00[0x1b8];
    ObjectIdList* m_pObjectList;
};

struct RoomList {
    int32_t m_nCount;
    Room* GetRoom(int32_t index, int32_t flags);
};

struct Area {
    uint8_t m_pad00[0x550];
    RoomList* m_pRoomList;
};

struct WorldManager {
    CurrentContext* GetCurrentContext();
    AreaEntry* GetNextAreaEntry(uint32_t areaIdx, int32_t type, uint32_t* pIter);
    Area* GetCurrentArea();
    GameObject* GetObjectById(const ObjectId& id);
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    WorldManager* m_pWorldManager;
};

extern AppManager* g_pAppManager;

struct AreaVisibilityController {
    void ResetFadeState();
    void sub_00413610();
};

void AreaVisibilityController::sub_00413610() {
    WorldManager* pWorld = g_pAppManager->m_pWorldManager;
    uint32_t areaIdx = pWorld->GetCurrentContext()->m_objId.GetAreaIndex();
    uint32_t iter = 0;
    ResetFadeState();

    for (AreaEntry* entry = pWorld->GetNextAreaEntry(areaIdx, 9, &iter);
         entry != 0;
         entry = pWorld->GetNextAreaEntry(areaIdx, 9, &iter)) {
        if (entry->GetObject()->GetVisual()->GetNode(0xff) != 0) {
            VisualComponent* pVis = entry->GetObject()->GetVisual();
            pVis->SetFade(entry->GetObject()->GetBaseAlpha(), 1.0f);
        }
    }

    Area* pArea = g_pAppManager->m_pWorldManager->GetCurrentArea();
    for (int32_t i = 0; i < pArea->m_pRoomList->m_nCount; ++i) {
        Room* pRoom = pArea->m_pRoomList->GetRoom(i, 0);
        if (pRoom != 0) {
            int32_t count = pRoom->m_pObjectList->m_nCount;
            ObjectId objId;
            for (int32_t j = 0; j < count; ++j) {
                objId = pRoom->m_pObjectList->GetAt(j);
                GameObject* pObj = pWorld->GetObjectById(objId);
                if (pObj != 0 &&
                    pObj->IsVisible() &&
                    !pObj->HasState(9) &&
                    !pObj->HasState(8) &&
                    pObj->GetVisual() != 0 &&
                    pObj->GetVisual()->GetNode(0xff) != 0 &&
                    pObj->m_fCurrentAlpha == 1.0f &&
                    (pObj->GetTargetAlpha() >= 1.0f || pObj->CanRestoreFade()) &&
                    pObj->GetVisual()->GetNode(0xff)->GetCurrentFade() < 1.0f) {
                    pObj->GetVisual()->SetFade(1.0f, 1.0f);
                }
            }
        }
    }
}
