// Function: je_crt_00458e50
// Address:  0x00458e50 (541 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:10:22.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458e50
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall activation method (VA 0x00458E50, 541 bytes, 167 instructions, returns int32_t 1) that attaches a game object to the active world scene, initializes its visual representation, schedules world-clock timers, and registers visual callbacks. Struct layout on this (ECX/ESI): +0x0C subcomponent header, +0x10 position Vector3, +0x1C orientation Vector3, +0x48 VisualModel* (vtable +0x08 AttachToScene, +0x0C GetPart(0xFF) returning VisualPart* with vtable +0x18 PlayAnimation and +0x64 RegisterCallback), +0x50/+0x54 start world day/ms, +0x58/+0x5C expiration day/ms, +0x60 timeout duration in seconds, +0x64 uint8_t timeout-enabled flag (checked against == 1), +0x68/+0x6C next periodic update day/ms (+5000 ms / 0x1388), and +0x70 active flag set to 1. External structures: AppManager (+0xA0 WorldManager*, +0xD0 WorldTimer*), GameWorld (+0x1C8 scene handle, +0x22C object list receiving const-ref to this), and AssertSystem (+0x08 AssertLogger*). ABI and codegen notes: MSVC .NET 2003 /EHsc emits a standard fs:0x0 SEH frame with 0x20 local bytes (4-byte const-ref temp for Add(this), 12-byte scoped LocalGuard with non-trivial destructor, and 16-byte ResRef16 stored as uint32_t[4] so /GS emits no stack cookie). Inline accessor methods (GetWorldManager, GetScene, GetLogger, GetWorldTimer, GetVisual, GetPosition, GetOrientation) match exact evaluation order and register allocation across L33-L48 and L93-L131, while /G7 lowers m_nTimeoutSec * 1000 to the exact shift/subtract/add chain. Edge cases: if GetPart(0xFF) returns null, an assertion is logged at line 351 (0x15F) before continuing; when m_bHasTimeout != 1, both expiration fields (+0x58, +0x5C) are filled with the 0xFFFFFFFF sentinel.
 */

#include "je_common.h"

struct GameObject;

struct ObjectList {
    void Add(GameObject * const &item);
};

struct GameWorld {
    uint8_t m_pad00[0x1c8];
    uint32_t m_nField1C8;
    uint8_t m_pad1CC[0x60];
    ObjectList m_objectList;
    uint32_t GetScene() { return m_nField1C8; }
};

struct WorldManager {
    GameWorld *GetWorld();
};

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct WorldTimer {
    void GetWorldTime(uint32_t *pDay, uint32_t *pMs);
    void AddWorldTimes(uint32_t nDay, uint32_t nMs, uint32_t nAddDay, uint32_t nAddMs, uint32_t *pOutDay, uint32_t *pOutMs);
};

struct AppManager {
    uint8_t m_pad00[0x08];
    AssertLogger *m_pAssertLogger;
    uint8_t m_pad0C[0x94];
    WorldManager *m_pWorldManager;
    uint8_t m_padA4[0x2c];
    WorldTimer *m_pWorldTimer;

    WorldManager *GetWorldManager() { return m_pWorldManager; }
    WorldTimer *GetWorldTimer() { return m_pWorldTimer; }
    AssertLogger *GetAssertLogger() { return m_pAssertLogger; }
};

extern AppManager *g_pAppManager;
struct AssertSystem {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AssertLogger *m_pLogger;
    AssertLogger *GetLogger() { return m_pLogger; }
};
extern AssertSystem *g_pAssertSystem;

struct VisualPart {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void PlayAnimation(const char *szAnim, float fSpeed, int32_t nFlags, int32_t nArg4, float fArg5, int32_t nArg6);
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
    virtual void RegisterCallback(const char *szArg1, const char *szArg2, GameObject *pObj, float fParam, int32_t nFlag);
};

struct VisualModel {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void AttachToScene(uint32_t nScene);
    virtual VisualPart *GetPart(uint32_t nPartId);
};

struct LocalGuard {
    uint32_t m_nData[3];
    LocalGuard();
    ~LocalGuard();
};

struct ResRef16 {
    uint32_t m_nData[4];
    ResRef16(const char *szName);
};

struct SubComponent {
    uint32_t m_nHeader;
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    void ApplyOrientation(Vector3 *pOrient);
};

struct GameObject {
    uint8_t m_pad00[0x0c];
    SubComponent m_sub;
    uint8_t m_pad28[0x20];
    VisualModel *m_pVisual;
    uint32_t m_nField4C;
    uint32_t m_nStartDay;
    uint32_t m_nStartMs;
    uint32_t m_nExpireDay;
    uint32_t m_nExpireMs;
    uint32_t m_nTimeoutSec;
    uint8_t m_bHasTimeout;
    uint8_t m_pad65[3];
    uint32_t m_nNextUpdateDay;
    uint32_t m_nNextUpdateMs;
    uint32_t m_nActive;

    const char *GetModelName();
    void LoadVisual(ResRef16 *pResRef, uint32_t nFlags);
    void UpdatePosition(Vector3 *pPos);
    VisualModel *GetVisual() { return m_pVisual; }
    Vector3 *GetPosition() { return &m_sub.m_vPosition; }
    Vector3 *GetOrientation() { return &m_sub.m_vOrientation; }
    int32_t sub_00458e50();
};

int32_t GameObject::sub_00458e50() {
    GameWorld *pWorld = g_pAppManager->GetWorldManager()->GetWorld();
    LocalGuard guard;
    ResRef16 resRef(GetModelName());
    LoadVisual(&resRef, 0xff);
    GetVisual()->AttachToScene(pWorld->GetScene());
    UpdatePosition(GetPosition());
    m_sub.ApplyOrientation(GetOrientation());
    if (GetVisual()->GetPart(0xff) == 0) {
        g_pAssertSystem->GetLogger()->Report(0x15f, "assert_file", "assert_expr");
    }
    GetVisual()->GetPart(0xff)->PlayAnimation("anim1", 1.0f, 1, 0, -1.0f, 0);
    GetVisual()->GetPart(0xff)->PlayAnimation("anim2", 1.0f, 0x20, 0, -1.0f, 0);
    pWorld->m_objectList.Add(this);
    g_pAppManager->GetWorldTimer()->GetWorldTime(&m_nStartDay, &m_nStartMs);
    if (m_bHasTimeout == 1) {
        g_pAppManager->GetWorldTimer()->AddWorldTimes(m_nStartDay, m_nStartMs, 0, m_nTimeoutSec * 1000, &m_nExpireDay, &m_nExpireMs);
    } else {
        m_nExpireDay = 0xffffffff;
        m_nExpireMs = 0xffffffff;
    }
    g_pAppManager->GetWorldTimer()->AddWorldTimes(m_nStartDay, m_nStartMs, 0, 5000, &m_nNextUpdateDay, &m_nNextUpdateMs);
    m_nActive = 1;
    GetVisual()->GetPart(0xff)->RegisterCallback("cb1_a", "cb1_b", this, 10.0f, 1);
    GetVisual()->GetPart(0xff)->RegisterCallback("cb2_a", "cb2_b", this, 10.0f, 1);
    return 1;
}
