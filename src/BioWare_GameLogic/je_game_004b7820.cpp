// Function: je_game_004b7820
// Address:  0x004b7820 (1070 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:51:26.138Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7820
/*
 * Notes:
 * sub_004b7820 is a Creature member that validates and applies a look-at target. Calling convention __thiscall: this in ecx (kept in esi), three stack arguments (oidTarget, fMaxDist, nArg3), ret 0xc. It first rejects a null visual object or bit 0x8 of m_nFlags (+0x4), then fetches look nodes 0xfe and 0xff through the visual-object vtable (slot +0xcc). A target oid equal to m_oidSelf (+0x8) or 0xffffffff goes to ClearLookAt, stores oidTarget into m_oidLookTarget (+0x554) and returns 0. The squared distance between the camera position (ClientApp+0x124 -> camera vtable +0x28) and m_vPosition (+0x44) is compared against 400.0f. The oid is resolved through g_pAppManager (+0xa0 -> ClientApp; GetGameObject at 0x461950 takes uint32_t*), validated with CanLookAt and IsValid (vtable +0x5c), and the transform position (vtable +0x74) is compared against fMaxDist*fMaxDist. The object type ((oid & g_nObjectTypeMask) >> shift) selects cases 9/5/2 for the visual owner and copies LookData at +0x564. A dialog entry index (g_pDialogSystem +0xeba0) or m_n52c is checked in g_pTableSystem+0x18; a hit clears the look and returns 1. On success it writes m_oidLookTarget and calls SetLookTarget on both nodes with the look handles, m_f55c+1.0f, m_f558, 0.25f and fMaxDist, returning 1. Invariant: every early exit either clears the look or leaves it untouched.
 */

#include "je_common.h"

struct LookNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100();
    virtual void SetLookTarget(LookNode *targetNode, uint32_t a2, uint32_t a3, float a4, float a5, float a6, float a7);
};

struct VisualObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual LookNode *GetNode(uint32_t nodeId);
};

struct VisualOwner {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual VisualObject *GetVisualObject();
};

struct TransformData {
    uint32_t pad00;
    Vector3 m_vPos;
};

struct GameObject {
    uint32_t m_nFlags;
    uint32_t m_oidSelf;

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual VisualOwner *AsType25();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual VisualOwner *AsType9();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual int32_t IsValid();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual TransformData *GetTransform();
};

struct Camera {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual Vector3 GetPosition();
};

extern uint32_t g_oidInvalid;

struct ClientApp {
    uint8_t pad00[0x124];
    Camera *m_pCamera;
    GameObject *GetGameObject(uint32_t *pOid);
};

struct AppManager {
    uint8_t pad00[0xa0];
    ClientApp *m_pClientApp;
    ClientApp *GetClientApp() { return m_pClientApp; }
};

struct DialogEntry {
    uint32_t pad00;
    int32_t m_nIndex;
};

struct Creature;

struct DialogManager {
    DialogEntry *FindEntry(Creature *pCreature);
};

struct DialogSystem {
    uint8_t pad00[0xeba0];
    DialogManager *m_pDialogMgr;
};

struct TableLookup {
    int32_t Check(int32_t idx, int32_t flag);
};

struct TableSystem {
    uint8_t pad00[0x18];
    TableLookup m_lookup;
};

struct LookData {
    uint32_t m_n00;
    uint32_t m_n04;
    uint32_t m_n08;
    LookData();
    ~LookData();
    void CopyFrom(const LookData *other);
    uint32_t GetHandle();
};

extern AppManager *g_pAppManager;
extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;
extern DialogSystem *g_pDialogSystem;
extern TableSystem *g_pTableSystem;
extern void __cdecl VecSub(Vector3 *out, const Vector3 &a, const Vector3 &b);



struct Creature : public VisualOwner {
    uint32_t m_nFlags;
    uint32_t m_oidSelf;
    uint8_t pad0C[0x38];
    Vector3 m_vPosition;
    uint8_t pad50[0x4d4];
    uint32_t m_n524;
    uint32_t pad528;
    int32_t m_n52c;
    uint8_t pad530[0x24];
    uint32_t m_oidLookTarget;
    float m_f558;
    float m_f55c;
    uint32_t m_n560;
    LookData m_lookData;

    void ClearLookAt();
    int32_t CanLookAt(GameObject *pObj, int32_t arg3);
    int32_t sub_004b7820(uint32_t oidTarget, float fMaxDist, int32_t nArg3);
};

int32_t Creature::sub_004b7820(uint32_t oidTarget, float fMaxDist, int32_t nArg3) {
    LookData localLook;

    if (GetVisualObject() == 0 || (m_nFlags & 8) != 0) {
        return 0;
    }

    LookNode *pNodeFE = GetVisualObject()->GetNode(0xfe);
    LookNode *pNodeFF = GetVisualObject()->GetNode(0xff);
    if (pNodeFE == 0 && pNodeFF == 0) {
        return 0;
    }

    if (oidTarget == m_oidSelf || oidTarget == 0xffffffff) {
        ClearLookAt();
        m_oidLookTarget = oidTarget;
        return 0;
    }
    if (m_oidLookTarget == m_oidSelf) {
        return 0;
    }

    Vector3 diff;
    ClientApp *pApp = g_pAppManager->m_pClientApp;
    VecSub(&diff, pApp->m_pCamera->GetPosition(), m_vPosition);
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z > 400.0f) {
        ClearLookAt();
        return 0;
    }

    if (oidTarget != g_oidInvalid) {
        GameObject *pCheck;
        { uint32_t oid = oidTarget; ClientApp *pa = g_pAppManager->m_pClientApp; pCheck = pa->GetGameObject(&oid); }
        if (pCheck == 0 || CanLookAt(pCheck, nArg3) == 0) {
            ClearLookAt();
            return 0;
        }
    }

    if (m_n524 == 0 || m_n560 == 0 || oidTarget == g_oidInvalid) {
        ClearLookAt();
        return 0;
    }

    GameObject *pTarget;
    { uint32_t oid = oidTarget; ClientApp *pa = g_pAppManager->m_pClientApp; pTarget = pa->GetGameObject(&oid); }
    if (pTarget == 0) {
        ClearLookAt();
        return 0;
    }

    if (pTarget->IsValid() == 0) {
        ClearLookAt();
        return 0;
    }

    TransformData *pTransform = pTarget->GetTransform();
    VecSub(&diff, pTransform->m_vPos, m_vPosition);
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z > fMaxDist * fMaxDist) {
        ClearLookAt();
        return 0;
    }

    VisualObject *pTargetVisual = 0;
    switch ((pTarget->m_oidSelf & g_nObjectTypeMask) >> g_nObjectTypeShift) {
        case 9:
            pTargetVisual = pTarget->AsType9()->GetVisualObject();
            if (pTargetVisual->GetNode(0xff) == 0) {
                return 0;
            }
            break;
        case 2:
        case 5:
            pTargetVisual = pTarget->AsType25()->GetVisualObject();
            localLook.CopyFrom(&m_lookData);
            break;
        default:
            ClearLookAt();
            return 0;
    }

    if (pTargetVisual == 0) {
        ClearLookAt();
        return 0;
    }

    DialogEntry *pEntry = g_pDialogSystem->m_pDialogMgr->FindEntry(this);
    int32_t idx = (pEntry != 0) ? pEntry->m_nIndex : m_n52c;
    if (idx >= 0 && g_pTableSystem->m_lookup.Check(idx, 0) != 0) {
        ClearLookAt();
        return 1;
    }

    m_oidLookTarget = oidTarget;
    if (pNodeFE != 0) {
        pNodeFE->SetLookTarget(pTargetVisual->GetNode(0xff), localLook.GetHandle(), m_lookData.GetHandle(), m_f55c + 1.0f, m_f558, 0.25f, fMaxDist);
    }
    if (pNodeFF != 0) {
        pNodeFF->SetLookTarget(pTargetVisual->GetNode(0xff), localLook.GetHandle(), m_lookData.GetHandle(), m_f55c + 1.0f, m_f558, 0.25f, fMaxDist);
    }
    return 1;
}
