// Function: je_crt_004e4150
// Address:  0x004e4150 (523 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:56.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4150
/*
 * Notes:
 * Purpose: CEntityManager::sub_004e4150 spawns and initializes a 0x14c-byte entity object inside the active scene manager, configures its Z-axis facing orientation from an integer yaw angle, appends it to the manager's entity list, and optionally registers it into a category slot. Struct offsets: CEntityManager+0x00 holds CSceneContext* (vtable+0x2c IsReady(), +0x08 context/world ID) and +0x04 holds the entity list subobject. CEntity (sizeof 0x14c) has a uint8_t slot/category index at +0x85 (0xff means unassigned) and an optional animation/orientation controller pointer at +0x130. ABI & codegen notes: __thiscall member function taking 6 stack arguments (ret 0x18) with a 0x38-byte local frame and MSVC /EHsc SEH states (0 around operator new + CEntity ctor, 1 and 2 around two 12-byte CResourceName temporaries implicitly constructed from string literals and destroyed immediately after Init). Passing GetContext()->GetContextId() via chained inline accessors causes MSVC 2003 to load [edi] and [eax+8] into eax interleaved with copying *pPos, while keeping pPos in ecx. Edge cases: returns 0 early without leaking memory if IsReady() fails, allocation fails, or Init() returns 0 (calling non-virtual ~CEntity and operator delete). Skips orientation assignment if m_pAnim (+0x130) is null and skips slot registration if m_nSlot (+0x85) equals 0xff.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct Quat {
    float x, y, z, w;
    Quat(Vec3 axis, float angle);
};

struct CResourceName {
    uint32_t m_data[3];
    CResourceName(const char* name);
    ~CResourceName();
};

struct CAnimController {
    void SetOrientation(const Quat* q);
};

struct CSceneContext {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int IsReady();
    uint32_t m_pad04;
    uint32_t m_nContextId;
    inline uint32_t GetContextId() const { return m_nContextId; }
};

struct CEntityManager;

struct CEntity {
    uint8_t m_pad00[0x85];
    uint8_t m_nSlot;
    uint8_t m_pad86[0x130 - 0x86];
    CAnimController* m_pAnim;
    uint8_t m_pad134[0x14c - 0x134];

    CEntity(CEntityManager* mgr);
    ~CEntity();
    int Init(uint32_t a1, uint32_t a2, uint32_t a5, uint32_t a3, uint32_t ctxId, int neg1, const CResourceName& r1, const CResourceName& r2, Vec3 vZero, Vec3 vPos);
    void UpdateFlag(int flag);
    void PostInit();
    void PrepareSlot();
};

struct CEntityList {
    void Add(CEntity* entity);
};

struct CEntityManager {
    CSceneContext* m_pContext;
    CEntityList m_list;

    inline CSceneContext* GetContext() const { return m_pContext; }
    void RegisterSlot(uint8_t slot, CEntity* entity);
    int sub_004e4150(uint32_t a1, uint32_t a2, uint32_t a3, const Vec3* pPos, uint32_t a5, int nAngle);
};

int CEntityManager::sub_004e4150(uint32_t a1, uint32_t a2, uint32_t a3, const Vec3* pPos, uint32_t a5, int nAngle) {
    if (!GetContext()->IsReady()) {
        return 0;
    }
    CEntity* pEntity = new CEntity(this);
    if (!pEntity) {
        return 0;
    }
    if (!pEntity->Init(a1, a2, a5, a3, GetContext()->GetContextId(), -1, "", "", Vec3(0.0f, 0.0f, 0.0f), *pPos)) {
        delete pEntity;
        return 0;
    }
    m_list.Add(pEntity);
    Quat q(Vec3(0.0f, 0.0f, 1.0f), (float)nAngle * 0.017453292f);
    if (pEntity->m_pAnim) {
        pEntity->m_pAnim->SetOrientation(&q);
    }
    pEntity->UpdateFlag(0);
    pEntity->PostInit();
    if (pEntity->m_nSlot != 0xff) {
        pEntity->PrepareSlot();
        RegisterSlot(pEntity->m_nSlot, pEntity);
    }
    return 1;
}
