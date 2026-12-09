// Function: je_game_004132a0
// Address:  0x004132a0 (873 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:29:55.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004132a0
/*
 * Notes:
 * CCameraController::UpdateOcclusionFade iterates all objects across every room in the active area and smoothly fades models near the camera horizontally between alpha 0.6 and 1.0, returning 1 if any object is currently within the fade radius.
 * 
 * Parameters & layout:
 * - this (CCameraController*): holds int m_bSkipAreaMatch at +0x94.
 * - vCameraPos (CVec3, passed by value): current camera world position copied into local vCamPos.
 * - Global g_pAppManager->m_pClientExoApp (+0xA0) provides GetActiveArea() (CArea: uint32_t m_nAreaId at +0x08, CRoomList* m_pRoomList at +0x550) and GetObjectById(const CObjectId&).
 * - Each CRoom holds CObjectIdArray* m_pObjectIds at +0x1B8 (count at +0x28). Each CGameObject holds CVec3 m_vPosition at +0x44, CObjectRef m_areaRef at +0x58C, uint32_t m_nAlphaBits at +0x790, CanFade(), and virtuals IsVisible (+0x94), IsHidden (+0xA4), GetModel (+0xCC), GetFadeRadius (+0xDC).
 * 
 * Algorithm & side effects:
 * - Skips objects with null model, null node 0xFF, or m_nAlphaBits != 0x3F800000 (1.0f).
 * - For visible, non-hidden fadeable objects (fRadius >= 1.0f || CanFade()), restores full opacity via GetModel()->SetAlpha(1.0f, 1.0f) if m_bSkipAreaMatch is set and m_areaRef matches pArea->m_nAreaId.
 * - Otherwise computes horizontal delta (vCamPos.x - vObjPos.x, vCamPos.y - vObjPos.y, 0), decrements node 0xFF alpha by 0.05f (setting bAnyFaded = 1) when LengthSquared() < (fRadius + 2.0f)^2 or increments by 0.05f otherwise, clamps to [0.6f, 1.0f], and applies changes to nodes 0xFF and (if present) 0xFE.
 * - Hidden or non-visible fadeable objects reset alpha via SetAlpha(1.0f, 1.0f).
 * 
 * Codegen: initializing fNewAlpha from GetNodeAlpha() and copying into fCurAlpha triggers the exact [esp+0x2C] spill and fsub/fadd 0.05f codegen with stack_delta=0.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(uint32_t id) : m_nId(id) {}
};

extern CObjectId g_idInvalidObject;

struct CObjectRef {
    uint32_t m_nId;
    uint16_t m_nType;
    uint16_t m_pad06;

    void GetId(CObjectId* pOutId);
};

struct CAurNode {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void SetNodeAlpha(float fAlpha); // +0x114
    virtual float GetNodeAlpha();            // +0x118
};

struct CAurObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAurNode* GetNode(int nNodeId); // +0x0C
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void SetAlpha(float fAlpha, float fBlend); // +0x7C
};

struct CGameObject {
    uint8_t m_pad04[0x40];
    CVec3 m_vPosition;       // +0x44
    uint8_t m_pad50[0x53C];
    CObjectRef m_areaRef;    // +0x58C
    uint8_t m_pad594[0x1FC];
    uint32_t m_nAlphaBits;   // +0x790

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual int IsVisible();           // +0x94
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual int IsHidden();            // +0xA4
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CAurObject* GetModel();    // +0xCC
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual float GetFadeRadius();     // +0xDC

    int CanFade();

    __forceinline CVec3 GetPosition() const {
        return m_vPosition;
    }
};

struct CObjectIdArray {
    uint8_t m_pad00[0x28];
    int m_nCount; // +0x28

    CObjectId GetObjectId(int nIndex);
};

struct CRoom {
    uint8_t m_pad00[0x1B8];
    CObjectIdArray* m_pObjectIds; // +0x1B8
};

struct CRoomList {
    int m_nCount; // +0x00

    CRoom* GetRoom(int nIndex, int bCreate);
};

struct CArea {
    uint8_t m_pad00[0x08];
    uint32_t m_nAreaId;     // +0x08
    uint8_t m_pad0C[0x544];
    CRoomList* m_pRoomList; // +0x550
};

struct CClientExoApp {
    CArea* GetActiveArea();
    CGameObject* GetObjectById(const CObjectId& id);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp; // +0xA0
};

extern CAppManager* g_pAppManager;

struct CCameraController {
    uint8_t m_pad00[0x94];
    int m_bSkipAreaMatch; // +0x94

    int UpdateOcclusionFade(CVec3 vCameraPos);
};

int CCameraController::UpdateOcclusionFade(CVec3 vCameraPos) {
    int bAnyFaded = 0;
    CVec3 vCamPos = vCameraPos;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    CArea* pArea = pApp->GetActiveArea();

    for (int i = 0; i < pArea->m_pRoomList->m_nCount; i++) {
        CRoom* pRoom = pArea->m_pRoomList->GetRoom(i, 1);
        if (pRoom != 0) {
            int nObjCount = pRoom->m_pObjectIds->m_nCount;
            CObjectId oid = g_idInvalidObject;
            for (int j = 0; j < nObjCount; j++) {
                oid = pRoom->m_pObjectIds->GetObjectId(j);
                CGameObject* pObj = pApp->GetObjectById(oid);
                if (pObj != 0 && pObj->GetModel() != 0 && pObj->GetModel()->GetNode(0xff) != 0 && pObj->m_nAlphaBits == 0x3f800000) {
                    float fRadius = pObj->GetFadeRadius();
                    if ((fRadius >= 1.0f || pObj->CanFade()) && !pObj->IsHidden() && pObj->IsVisible()) {
                        CObjectId areaId;
                        if (m_bSkipAreaMatch != 0 && (pObj->m_areaRef.GetId(&areaId), areaId.m_nId == pArea->m_nAreaId)) {
                            pObj->GetModel()->SetAlpha(1.0f, 1.0f);
                        } else {
                            CVec3 vObjPos = pObj->GetPosition();
                            CVec3 vDelta;
                            vDelta = CVec3(vCamPos.x - vObjPos.x, vCamPos.y - vObjPos.y, 0.0f);
                            float fNewAlpha = pObj->GetModel()->GetNode(0xff)->GetNodeAlpha();
                            float fCurAlpha = fNewAlpha;
                            float fThresh = fRadius + 2.0f;
                            if (vDelta.LengthSquared() < fThresh * fThresh) {
                                fNewAlpha -= 0.05f;
                                bAnyFaded = 1;
                            } else {
                                fNewAlpha += 0.05f;
                            }
                            if (!(fNewAlpha < 1.0f)) fNewAlpha = 1.0f;
                            else if (!(fNewAlpha > 0.6f)) fNewAlpha = 0.6f;
                            if (fNewAlpha != fCurAlpha) {
                                pObj->GetModel()->GetNode(0xff)->SetNodeAlpha(fNewAlpha);
                                if (pObj->GetModel()->GetNode(0xfe) != 0) {
                                    pObj->GetModel()->GetNode(0xfe)->SetNodeAlpha(fNewAlpha);
                                }
                            }
                        }
                    } else if (fRadius >= 1.0f || pObj->CanFade()) {
                        pObj->GetModel()->SetAlpha(1.0f, 1.0f);
                    }
                }
            }
        }
    }

    return bAnyFaded;
}
