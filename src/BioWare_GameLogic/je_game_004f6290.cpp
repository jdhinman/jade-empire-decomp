// Function: je_game_004f6290
// Address:  0x004f6290 (573 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:20.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f6290
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall collision/hit-target lookup method (VA 0x004F6290, 573 bytes, 171 instructions, ret 0x8) returning a 4-byte non-POD ObjectID by value via hidden sret pointer ([esp+0x30]) and writing a collision hit bitmask into outHitFlags ([esp+0x34]).
 * 
 * Purpose & Behavior: Searches a 2.0-unit radius (0x40000000 = 2.0f) around this->m_vOrigin (+0x08) in the current area (extracted from g_pGameApp->GetWorld()->m_areaId at world+0x11C via a bitflag/mask/shift bitfield helper) across four BioWare object type categories in priority order {2, 9, 8, 5}. For each returned object ID from GameWorld::GetObjectsInRadius (callee je_game_00460920), it resolves the GameObject* via GameWorld::GetObjectById (callee je_game_00461950), skipping null objects, the query's own owner (this->m_pOwner at +0x1C), non-collidable objects (vtable +0x94 returning 0), and any object whose ID matches m_pOwner->m_nIgnoredId (+0x374). Depending on object type, it resolves a CollisionGeom* pointer: types 2 and 5 cast via vtable +0x18, check vtable +0xA4 (skipping disabled objects by clearing pGeom to NULL), and read m_pGeom at +0x37C; type 9 casts via vtable +0x3C and reads m_pGeom at +0x3C0; type 8 leaves pGeom unchanged from the outer scope. When pGeom is non-null, this->m_pCollider (+0x28) invokes TestCollision(pGeom, 0) (callee je_crt_00453fa0) and stores the resulting bitmask in *outHitFlags. On the first non-zero hit mask, it scans nodes 0..pGeom->m_nNumNodes-1 (+0x18) for the lowest set bit (hitMask & (1 << k)), copies the matching node's Vector3 position from pGeom->m_ppNodes[k]+0x60 (m_ppNodes at +0x14) into this->m_vHitPos (+0x40), terminates both search loops, and returns the winning ObjectID (or g_nInvalidObjectId if no hit).
 * 
 * ABI & Codegen Rationale: Because ObjectID defines a user default constructor and copy constructor delegating to operator= with a self-assignment guard (if (this != &rhs)), MSVC 2003 x86 passes a hidden first stack sret pointer (producing ret 0x8 for 1 explicit pointer arg + sret) and retains the cmp/je self-copy check only on the return copy while constant-folding resultId = currentId. Using an inline GameApp::GetWorld() accessor matches the exact register/evaluation scheduling of g_pGameApp->m_pWorld before argument pushes, declaring types[4] before areaIdx places its 4 immediate stores ahead of the bitfield branch, and opposite if-branch polarity between case 2 and case 5 prevents MSVC from collapsing the two case headers while preserving tail-merging of the shared NULL and +0x37C blocks.
 * 
 * Edge Cases: If type 8 encounters a valid collidable object after an earlier type failed collision with a non-null pGeom, pGeom is retained across iterations because it is initialized once before the outer loop. If hitMask is non-zero but no bit in 0..m_nNumNodes-1 is set (or m_nNumNodes <= 0), m_vHitPos is left unmodified while the winning ObjectID and hitMask are still returned.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nIdTypeFlag;
extern uint32_t g_nIdMaskHigh;
extern uint32_t g_nIdShiftHigh;
extern uint32_t g_nIdMaskLow;
extern uint32_t g_nIdShiftLow;

struct ObjectID {
    uint32_t m_id;

    ObjectID() : m_id(g_nInvalidObjectId) {}
    ObjectID(const ObjectID& rhs) {
        *this = rhs;
    }
    ObjectID& operator=(const ObjectID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
        return *this;
    }
    ObjectID& operator=(uint32_t id) {
        m_id = id;
        return *this;
    }
    uint32_t GetAreaIndex() const {
        if (m_id & g_nIdTypeFlag) {
            return (m_id & g_nIdMaskHigh) >> g_nIdShiftHigh;
        }
        return (m_id & g_nIdMaskLow) >> g_nIdShiftLow;
    }
};

struct CollisionNode {
    uint8_t m_pad00[0x60];
    Vector3 m_vHitPos;
};

struct CollisionGeom {
    uint8_t m_pad00[0x14];
    CollisionNode** m_ppNodes;
    int32_t m_nNumNodes;
};

struct Collider {
    uint32_t TestCollision(CollisionGeom* pGeom, int32_t flag);
};

struct CreatureSub {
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
    virtual void vfn_a0(); virtual int32_t IsDisabled();

    uint8_t m_pad04[0x378];
    CollisionGeom* m_pGeom;
};

struct PlaceableSub {
    uint8_t m_pad00[0x3c0];
    CollisionGeom* m_pGeom;
};

struct GameObject {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual CreatureSub* AsCreature(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual PlaceableSub* AsPlaceable();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual int32_t IsCollidable();

    uint8_t m_pad04[0x370];
    uint32_t m_nIgnoredId;
};

struct GameWorld {
    uint8_t m_pad00[0x11c];
    ObjectID m_areaId;

    uint32_t GetObjectsInRadius(uint32_t areaIdx, Vector3* pPos, int32_t objType, float radius, uint32_t** ppIds, int32_t b1, int32_t b2);
    GameObject* GetObjectById(const ObjectID* pId);
};

struct GameApp {
    uint8_t m_pad00[0xa0];
    GameWorld* m_pWorld;
    GameWorld* GetWorld() { return m_pWorld; }
};

extern GameApp* g_pGameApp;

struct HitQuery {
    uint8_t m_pad00[0x8];
    Vector3 m_vOrigin;
    uint8_t m_pad14[0x8];
    GameObject* m_pOwner;
    uint8_t m_pad20[0x8];
    Collider* m_pCollider;
    uint8_t m_pad2c[0x14];
    Vector3 m_vHitPos;

    ObjectID sub_004f6290(uint32_t* outHitFlags);
};

ObjectID HitQuery::sub_004f6290(uint32_t* outHitFlags) {
    ObjectID currentId;
    ObjectID resultId;
    CollisionGeom* pGeom = 0;
    int32_t types[4] = { 2, 9, 8, 5 };
    uint32_t areaIdx = g_pGameApp->GetWorld()->m_areaId.GetAreaIndex();
    *outHitFlags = 0;

    for (int32_t j = 0; *outHitFlags == 0 && j < 4; ++j) {
        uint32_t* pIds = 0;
        int32_t objType = types[j];
        uint32_t count = g_pGameApp->GetWorld()->GetObjectsInRadius(areaIdx, &m_vOrigin, objType, 2.0f, &pIds, 1, 1);
        for (uint32_t i = 0; *outHitFlags == 0 && i < count; ++i) {
            currentId = pIds[i];
            GameObject* pObj = g_pGameApp->GetWorld()->GetObjectById(&currentId);
            if (pObj != 0 && pObj != m_pOwner && pObj->IsCollidable() && currentId.m_id != m_pOwner->m_nIgnoredId) {
                switch (objType) {
                case 2:
                    if (!pObj->AsCreature()->IsDisabled()) {
                        pGeom = pObj->AsCreature()->m_pGeom;
                    } else {
                        pGeom = 0;
                    }
                    break;
                case 5:
                    if (pObj->AsCreature()->IsDisabled()) {
                        pGeom = 0;
                    } else {
                        pGeom = pObj->AsCreature()->m_pGeom;
                    }
                    break;
                case 9:
                    pGeom = pObj->AsPlaceable()->m_pGeom;
                    break;
                }
                if (pGeom != 0) {
                    uint32_t hitMask = m_pCollider->TestCollision(pGeom, 0);
                    *outHitFlags = hitMask;
                    if (hitMask != 0) {
                        for (int32_t k = 0; k < pGeom->m_nNumNodes; ++k) {
                            if ((hitMask & (1 << k)) != 0) {
                                m_vHitPos = pGeom->m_ppNodes[k]->m_vHitPos;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (*outHitFlags != 0) {
        resultId = currentId;
    }
    return resultId;
}
