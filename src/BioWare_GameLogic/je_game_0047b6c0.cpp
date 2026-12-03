// Function: je_game_0047b6c0
// Address:  0x0047b6c0 (586 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:12.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b6c0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall NWScript virtual machine command handler (VA 0x0047B6C0, 586 bytes, 181 instructions, ret 0x8, 0x30-byte local frame) on CNWVirtualMachineCommands implementing ActionMoveToLocation / ActionForceMoveToLocation. It fetches the VM pointer from [g_pApp+0x9c] and pops a CScriptLocation engine structure (type 2: Vector3 m_vPosition at +0x00, Vector3 m_vOrientation at +0x0c, uint32_t m_oidArea at +0x18), copies position/area/orientation to locals (initializing position to (-1,-1,-1), orientation to (0,0,0), and bRun to 0), destroys the popped CScriptLocation via delete (non-virtual dtor + operator delete, with MSVC shrink-wrapping push/pop ebx around the delete and subsequent StackPopInteger(&bRun) call), returning -100 (0xFFFFFF9C) on either stack pop failure. When m_bValidObjectRunScript (+0x04) == 1, it resolves m_oidObjectRunScript (+0x08) through [g_pApp+0xa0] (CGameObjectArray::GetGameObject taking const CObjectID& with an implicit converting constructor from uint32_t, materializing temporaries in the shared esp+0x18 slot also later reused for fRange = 20.0f). If the lookup equals g_cObjectArraySuccess, it checks vtable slot +0x18 (AsWSObject) twice—first for non-null, then calling IsCommandable. It then resolves oidArea via GetGameObject, falling back to pObj->GetArea() on lookup failure, verifies pArea is non-null and its masked/shifted object type at [pArea+0x08] equals 7 (area), and queues move action 1 (group 0xFFFF) with 8 typed parameters (pos x/y/z, oidArea, bRun, fRange=20.0f, orient x/y) plus 4 zero-padded trailing pairs via AddActionToFront when nCommandId == 0xD6 or AddAction otherwise, returning 0.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nId;
    CObjectID(uint32_t id) : m_nId(id) {}
};

struct CScriptLocation {
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    uint32_t m_oidArea;
    ~CScriptLocation();
};

struct CWSObject {
    int32_t IsCommandable();
};

struct CGameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual CWSObject *AsWSObject();

    uint32_t m_nField04;
    uint32_t m_nFlags;

    CGameObject *GetArea();
    void AddActionToFront(uint32_t nActionId, uint16_t nGroupId,
        uint32_t t1 = 0, void *p1 = 0, uint32_t t2 = 0, void *p2 = 0,
        uint32_t t3 = 0, void *p3 = 0, uint32_t t4 = 0, void *p4 = 0,
        uint32_t t5 = 0, void *p5 = 0, uint32_t t6 = 0, void *p6 = 0,
        uint32_t t7 = 0, void *p7 = 0, uint32_t t8 = 0, void *p8 = 0,
        uint32_t t9 = 0, void *p9 = 0, uint32_t t10 = 0, void *p10 = 0,
        uint32_t t11 = 0, void *p11 = 0, uint32_t t12 = 0, void *p12 = 0);
    void AddAction(uint32_t nActionId, uint16_t nGroupId,
        uint32_t t1 = 0, void *p1 = 0, uint32_t t2 = 0, void *p2 = 0,
        uint32_t t3 = 0, void *p3 = 0, uint32_t t4 = 0, void *p4 = 0,
        uint32_t t5 = 0, void *p5 = 0, uint32_t t6 = 0, void *p6 = 0,
        uint32_t t7 = 0, void *p7 = 0, uint32_t t8 = 0, void *p8 = 0,
        uint32_t t9 = 0, void *p9 = 0, uint32_t t10 = 0, void *p10 = 0,
        uint32_t t11 = 0, void *p11 = 0, uint32_t t12 = 0, void *p12 = 0);
};

struct CVirtualMachine {
    int32_t StackPopEngineStructure(int32_t nStructType, void **ppStruct);
    int32_t StackPopInteger(int32_t *pVal);
};

struct CGameObjectArray {
    uint8_t GetGameObjectRaw(const CObjectID &oid, CGameObject **ppObj);
    uint8_t GetGameObject(const CObjectID &oid, CGameObject **ppObj) {
        return GetGameObjectRaw(oid, ppObj);
    }
};

struct CServerApp {
    uint8_t pad00[0x9c];
    CVirtualMachine *m_pVM;
    CGameObjectArray *m_pObjectArray;
};

extern CServerApp *g_pApp;
extern uint8_t g_cObjectArraySuccess;
extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

struct CNWVirtualMachineCommands {
    uint32_t m_nField00;
    int32_t m_bValidObjectRunScript;
    uint32_t m_oidObjectRunScript;

    int32_t sub_0047b6c0(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::sub_0047b6c0(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine *pVM = g_pApp->m_pVM;
    Vector3 vPos;
    vPos.x = -1.0f;
    vPos.y = -1.0f;
    vPos.z = -1.0f;
    int32_t bRun = 0;
    Vector3 vOrient;
    vOrient.x = 0.0f;
    vOrient.y = 0.0f;
    vOrient.z = 0.0f;
    uint32_t oidArea;
    CScriptLocation *pLoc;

    if (!pVM->StackPopEngineStructure(2, (void **)&pLoc)) {
        return -100;
    }
    vPos = pLoc->m_vPosition;
    oidArea = pLoc->m_oidArea;
    vOrient = pLoc->m_vOrientation;
    delete pLoc;

    if (!pVM->StackPopInteger(&bRun)) {
        return -100;
    }

    if (m_bValidObjectRunScript == 1) {
        CGameObject *pObj;
        if (g_pApp->m_pObjectArray->GetGameObject(m_oidObjectRunScript, &pObj) == g_cObjectArraySuccess) {
            if (pObj->AsWSObject() && pObj->AsWSObject()->IsCommandable()) {
                CGameObject *pArea;
                if (g_pApp->m_pObjectArray->GetGameObject(oidArea, &pArea) != g_cObjectArraySuccess) {
                    pArea = pObj->GetArea();
                }
                if (pArea && ((pArea->m_nFlags & g_nObjectTypeMask) >> g_nObjectTypeShift) == 7) {
                    float fRange = 20.0f;
                    if (nCommandId == 0xd6) {
                        pObj->AddActionToFront(1, 0xffff,
                            2, &vPos.x, 2, &vPos.y, 2, &vPos.z,
                            3, &oidArea, 1, &bRun, 2, &fRange,
                            2, &vOrient.x, 2, &vOrient.y);
                        return 0;
                    }
                    pObj->AddAction(1, 0xffff,
                        2, &vPos.x, 2, &vPos.y, 2, &vPos.z,
                        3, &oidArea, 1, &bRun, 2, &fRange,
                        2, &vOrient.x, 2, &vOrient.y);
                }
            }
        }
    }
    return 0;
}
