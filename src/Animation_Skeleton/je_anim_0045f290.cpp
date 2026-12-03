// Function: je_anim_0045f290
// Address:  0x0045f290 (1304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:08.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0045f290
/*
 * Notes:
 * Purpose: ObjectList::sub_0045f290 (in Animation_Skeleton.cpp) performs a proximity search over all objects in an object list to find up to maxCount (clamped to 31) nearest targetable objects within maxDist of queryPos, writing their object IDs sorted by ascending adjusted squared distance into outObjIds.
 * 
 * Key struct layouts and offsets:
 * - ObjectList: +0x00 GameObject** m_pObjects, +0x04 uint32_t m_nCount1, +0x08 uint32_t m_nCount2 (total count = m_nCount2 + m_nCount1).
 * - GameObject: +0x04 m_nFlags04 (bit 0x4 excludes placeable proximity flag updates), +0x08 m_nObjectId (filtered by g_nObjectFlagMask), +0x38 m_nField38 (-1 skips interactive objects when filterType == 1). Vtable slots: +0x18 AsCreature(), +0x24 AsInteractive(), +0x3c AsPlaceable(), +0x5c IsTargetable(), +0x74 GetTransform(), +0x94 IsValidObj().
 * - TransformData: +0x04 Vector3 m_vPosition (returned by const ref via GetPos() after asserting GetTransform() != 0 at line 0xe3).
 * - PlaceableObj: +0x234 ModelContainer (vtable +0x0c GetNode(0xff) -> ModelNode vtable +0xb0 GetOrientation), +0x3cc PlaceableConfig* (+0xc0 == 1 grants 2.0f radius adjustment and updates highlight flag), +0x51c m_nField51C (set to 1 if distSq < 225.0f else 0 when client +0x121c != 0).
 * - CreatureObj: vtable +0xdc GetRadius() (doubled for the player's object ID, otherwise minus 0.5f); HasState(9) and HasState(8) exclude creatures when filterType == 1.
 * - InteractiveObj: +0x1c InteractiveData* (asserted non-null at line 0x160; +0xa8 == 0 skips when filterType == 1).
 * - AppSystem: +0xa0 ServerApp* -> GetClient() -> GetPlayerId() (returns 4-byte ObjectIdVal via hidden sret pointer because it has a user-defined constructor) and ClientApp +0x121c.
 * 
 * ABI & codegen notes: MSVC 2003 __thiscall with 5 stack args (ret 0x14, 0xb0 local frame). A single initialization loop triggers MSVC loop fission into rep stos for dists[31] plus a scalar loop for outObjIds (due to pointer aliasing with g_nInvalidObjectId). Binding ServerApp *pServer = g_pApp->m_pServer before calling GetClient()->GetPlayerId() keeps ecx/edx register allocation exact, TransformData::GetPos() preserves add eax,4 before dereferencing, and sequential distSq += dx*dx; distSq += dy*dy; plus single-precision float dist after sqrt matches the exact x87 stack schedule.
 * 
 * Edge cases: maxCount > 31 is clamped to 31; maxCount <= 0 skips initialization and insertion; negative adjusted distances clamp distSq to 0.0f; placeables without a nearest skeleton part are skipped when filterType == 1 and fall back to GetPosition() otherwise.
 */

#include "je_common.h"

extern "C" void * __cdecl memmove(void *dst, const void *src, uint32_t count);
extern "C" double __cdecl SqrtDouble(double x);



struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

struct ObjectIdVal {
    uint32_t value;
    ObjectIdVal() {}
};

struct ClientApp {
    uint8_t pad00[0x121c];
    int32_t m_nField121C;

    ObjectIdVal GetPlayerId();
};

struct ServerApp {
    ClientApp *GetClient();
};

struct AppSystem {
    uint8_t pad00[0xa0];
    ServerApp *m_pServer;
    inline ServerApp *GetServer() { return m_pServer; }
};

struct TransformData {
    uint32_t m_nPad00;
    Vector3 m_vPosition;
    inline const Vector3 &GetPos() const { return m_vPosition; }
};

struct CreatureObj {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8();
    virtual float GetRadius();

    int32_t HasState(int32_t state);
};

struct InteractiveData {
    uint8_t pad00[0xa8];
    int32_t m_nFieldA8;
};

struct InteractiveObj {
    uint8_t pad00[0x1c];
    InteractiveData *m_pData1C;
};

struct ModelNode {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void GetOrientation(Quaternion *out);
};

struct ModelContainer {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual ModelNode *GetNode(int32_t idx);
};

struct SkeletonPart {
    const Vector3 *TransformPoint(Vector3 pos, Quaternion quat);
};

struct PlaceableConfig {
    uint8_t pad00[0xc0];
    int32_t m_nFieldC0;
};

struct PlaceableObj {
    uint8_t pad00[0x234];
    ModelContainer m_ModelContainer;
    uint8_t pad238[0x194];
    PlaceableConfig *m_pConfig3CC;
    uint8_t pad3d0[0x14c];
    int32_t m_nField51C;

    SkeletonPart *FindNearestPart(Vector3 pos);
};

extern AssertSystem *g_pAssertSystem;
extern AppSystem *g_pApp;
extern const char g_szAssertFile1[];
extern const char g_szAssertExpr1[];
extern const char g_szAssertFile2[];
extern const char g_szAssertExpr2[];
extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nObjectFlagMask;

struct GameObject {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual CreatureObj *AsCreature();
    virtual void v1c(); virtual void v20();
    virtual InteractiveObj *AsInteractive();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual PlaceableObj *AsPlaceable();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58();
    virtual int32_t IsTargetable();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual void v70();
    virtual TransformData *GetTransform();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8c(); virtual void v90();
    virtual int32_t IsValidObj();

    uint32_t m_nFlags04;
    uint32_t m_nObjectId;
    uint32_t m_pad0c[11];
    int32_t m_nField38;

    inline const Vector3 &GetPosition() {
        if (GetTransform() == 0) {
            g_pAssertSystem->logger->Report(0xe3, g_szAssertFile2, g_szAssertExpr2);
        }
        return GetTransform()->GetPos();
    }
};

struct ObjectList {
    GameObject **m_pObjects;
    uint32_t m_nCount1;
    uint32_t m_nCount2;

    void sub_0045f290(const Vector3 *queryPos, float maxDist, uint32_t *outObjIds, int32_t maxCount, int32_t filterType);
};

void ObjectList::sub_0045f290(const Vector3 *queryPos, float maxDist, uint32_t *outObjIds, int32_t maxCount, int32_t filterType) {
    float dists[31];
    if (maxCount > 31) {
        maxCount = 31;
    }
    int32_t bFlag = 0;
    float radiusAdj = 0.0f;
    for (int32_t k = 0; k < maxCount; ++k) {
        dists[k] = maxDist * maxDist + 1.0f;
        outObjIds[k] = g_nInvalidObjectId;
    }

    for (uint32_t idx = 0; idx < m_nCount2 + m_nCount1; ++idx) {
        GameObject *obj = m_pObjects[idx];
        if (!obj->IsValidObj()) {
            continue;
        }
        if ((obj->m_nObjectId & g_nObjectFlagMask) != 0) {
            continue;
        }
        if (filterType == 1) {
            if (obj->AsCreature() != 0) {
                CreatureObj *creature = obj->AsCreature();
                if (creature->HasState(9) || creature->HasState(8)) {
                    continue;
                }
            }
            if (obj->AsInteractive() != 0) {
                if (obj->m_nField38 == -1) {
                    continue;
                }
                InteractiveObj *inter = obj->AsInteractive();
                if (inter->m_pData1C == 0) {
                    g_pAssertSystem->logger->Report(0x160, g_szAssertFile1, g_szAssertExpr1);
                }
                if (inter->m_pData1C->m_nFieldA8 == 0) {
                    continue;
                }
            }
        }
        if (!obj->IsTargetable()) {
            continue;
        }

        Vector3 objPos;
        if (obj->AsPlaceable() != 0) {
            SkeletonPart *part = obj->AsPlaceable()->FindNearestPart(*queryPos);
            if (part != 0) {
                Quaternion quat;
                obj->AsPlaceable()->m_ModelContainer.GetNode(0xff)->GetOrientation(&quat);

                objPos = *part->TransformPoint(obj->GetPosition(), quat);

                radiusAdj = 0.0f;
                if (obj->AsPlaceable()->m_pConfig3CC->m_nFieldC0 == 1) {
                    radiusAdj = 2.0f;
                }
                bFlag = 1;
            } else {
                if (filterType == 1) {
                    continue;
                }
                objPos = obj->GetPosition();
            }
        } else if (obj->AsCreature() != 0) {
            objPos = obj->GetPosition();
            ServerApp *pServer = g_pApp->m_pServer;
            if (obj->m_nObjectId == pServer->GetClient()->GetPlayerId().value) {
                radiusAdj = obj->AsCreature()->GetRadius() * 2.0f;
            } else {
                radiusAdj = obj->AsCreature()->GetRadius() - 0.5f;
            }
        } else {
            objPos = obj->GetPosition();
        }

        float dz = queryPos->z - objPos.z;
        float dy = queryPos->y - objPos.y;
        float dx = queryPos->x - objPos.x;
        float distSq = dz * dz;
        distSq += dx * dx;
        distSq += dy * dy;

        if (radiusAdj > 0.0f) {
            float dist = (float)SqrtDouble(distSq) - radiusAdj;
            if (dist > 0.0f) {
                distSq = dist * dist;
            } else {
                distSq = 0.0f;
            }
        }

        if (bFlag != 0 && (obj->m_nFlags04 & 4) == 0 && obj->AsPlaceable() != 0 &&
            obj->AsPlaceable()->m_pConfig3CC->m_nFieldC0 == 1 &&
            g_pApp->m_pServer->GetClient()->m_nField121C != 0) {
            if (distSq < 225.0f) {
                obj->AsPlaceable()->m_nField51C = 1;
            } else {
                obj->AsPlaceable()->m_nField51C = 0;
            }
        }

        for (int32_t j = 0; j < maxCount - 1; ++j) {
            if (distSq < dists[j]) {
                memmove(&dists[j + 1], &dists[j], (maxCount - j - 1) * sizeof(float));
                memmove(&outObjIds[j + 1], &outObjIds[j], (maxCount - j - 1) * sizeof(uint32_t));
                dists[j] = distSq;
                outObjIds[j] = obj->m_nObjectId;
                break;
            }
        }
    }
}
