// Function: je_game_0047ba40
// Address:  0x0047ba40 (750 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:35:46.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ba40
/*
 * Notes:
 * BioWare Aurora Engine NWScript virtual machine command handler `CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation(int nCommandId, int nParameters)` (BioWare_GameLogic.cpp, VA 0x0047BA40, 750 bytes, 243 instructions). Calling convention & ABI: `__thiscall` (`this` in `ECX`, `nCommandId` at `[esp+0x58]`, `nParameters` at `[esp+0x5c]`, callee-cleaned `ret 0x8`, `0x44`-byte local stack frame protected by a `/GS` security cookie at `[esp+0x50]` triggered by the 16-byte `CActionResRef` character buffer at `[esp+0x40]`). Returns `0` on normal execution or `-100` (`0xFFFFFF9C`) on VM stack underflow. Struct layouts & callees: `CVirtualMachineCommands` holds `m_bValidObjectRunScript` (`+0x04`, `int32_t`) and `m_oidObjectRunScript` (`+0x08`, `uint32_t`). Global `g_pApp` (`0x0076C924`) provides `CVirtualMachine* m_pVM` (`+0x9C`) and `CGameObjectArray* m_pObjectArray` (`+0xA0`). `CScriptLocation` (engine structure type `2`) stores `CVector m_vPosition` (`+0x00`), `CVector m_vOrientation` (`+0x0C`), and `uint32_t m_oidArea` (`+0x18`) with a non-virtual destructor (`0x005E5400`). `CGameObject` exposes `AsCreature()` at vtable `+0x18`, `CanAcceptAction()` (`0x00479BC0`), `GetArea()` (`0x004D8180`), `GetPosition()` (`0x004123D0`), and 26-argument `AddAction()` (`0x00479BE0`). `CGameArea` exposes `AsArea()` at vtable `+0x2C` and 5-argument `ComputeAwayVector(CVector vCurPos, CVector vAvoidPos, float fRange, float fPersonalSpace, uint32_t oidSelf)` (`0x00411380`). `CCreature` exposes 0-argument `GetPersonalSpace()` at vtable `+0xDC` and 8-argument `AddMoveToPointAction()` (`0x004D0FC0`). Behavior & edge cases: Pops `CScriptLocation* pLoc`, `int32_t bRun`, `float fMoveAwayRange`, and (when `nParameters > 3`) optional `int32_t nParam4` (default `-1`); on first pop failure returns `-100` without freeing `pLoc`, and on subsequent failures deletes `pLoc` before returning `-100`. When `m_bValidObjectRunScript == 1`, resolves `m_oidObjectRunScript` via `GetGameObject`, checks `AsCreature()` and `CanAcceptAction() == 1`, resolves `pLoc->m_oidArea` via `GetAreaObject`, and confirms `pArea` is a valid area matching `pObj->GetArea()`. If `VectorMagnitude(*pObj->GetPosition() - vLocPos) <= fMoveAwayRange` (`fnstsw ax; test ah, 0x41; jp`), computes an escape destination via `pArea->ComputeAwayVector(...)`. If `vDest != *pObj->GetPosition()`, enqueues `AddMoveToPointAction(0xFFFF, vDest, -1, bRun, 0.0f, 0.0f, nParam4, -1)`; regardless of whether `vDest` differed, queues action `0x18` (group `0xFFFE`) with `pLoc->m_vPosition.x/y/z`, `bRun`, `fMoveAwayRange`, `nTen = 10`, and `nParam4`, then deletes `pLoc` and returns `0`. MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`) codegen rationale: Defining binary `operator-(const CVector&, const CVector&)` in the same translation unit with `__declspec(noinline)` enables `c2.dll`'s intraprocedural mod/ref analysis to prove `vLocPos` is not mutated by `operator-`, keeping `vLocPos.x` live in `EBP` across `GetAreaObject`/`VectorMagnitude`/`GetPersonalSpace`. This creates a 5-way live-range overlap at the `ComputeAwayVector` call (`this`, `pArea`, `pCreature`, `pCurPos`, `vLocPos.x`), spilling `this` (`EDI`) to `[esp+0x24]` (`sub esp, 0x44`) and matching all 243 instructions and stack slots identically. Passing `const CObjectID&` temporaries with an implicit `uint32_t` constructor overlays `oidSelf`, `oidArea`, and `nTen` onto the dead `nParameters` argument slot `[esp+0x5c]`.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectID {
    uint32_t m_nId;
    CObjectID(uint32_t id) : m_nId(id) {}
};

struct CActionResRef {
    char m_szResRef[16];
    CActionResRef();
};

struct CScriptLocation {
    CVector m_vPosition;
    CVector m_vOrientation;
    uint32_t m_oidArea;
    ~CScriptLocation();
    CVector& GetPosition() { return m_vPosition; }
    uint32_t GetAreaId() { return m_oidArea; }
};

__declspec(noinline) CVector operator-(const CVector& a, const CVector& b) { return CVector(a.x - b.x, a.y - b.y, a.z - b.z); }
extern float VectorMagnitude(const CVector& v);
extern int32_t operator!=(const CVector& a, const CVector& b);

struct CGameArea {
    virtual void vfn00(); virtual void vfn04(); virtual void vfn08(); virtual void vfn0c();
    virtual void vfn10(); virtual void vfn14(); virtual void vfn18(); virtual void vfn1c();
    virtual void vfn20(); virtual void vfn24(); virtual void vfn28();
    virtual CGameArea* AsArea();

    CVector ComputeAwayVector(CVector vCurPos, CVector vAvoidPos, float fRange, float fPersonalSpace, uint32_t oidSelf);
};

struct CCreature {
    virtual void vfn00(); virtual void vfn04(); virtual void vfn08(); virtual void vfn0c();
    virtual void vfn10(); virtual void vfn14(); virtual void vfn18(); virtual void vfn1c();
    virtual void vfn20(); virtual void vfn24(); virtual void vfn28(); virtual void vfn2c();
    virtual void vfn30(); virtual void vfn34(); virtual void vfn38(); virtual void vfn3c();
    virtual void vfn40(); virtual void vfn44(); virtual void vfn48(); virtual void vfn4c();
    virtual void vfn50(); virtual void vfn54(); virtual void vfn58(); virtual void vfn5c();
    virtual void vfn60(); virtual void vfn64(); virtual void vfn68(); virtual void vfn6c();
    virtual void vfn70(); virtual void vfn74(); virtual void vfn78(); virtual void vfn7c();
    virtual void vfn80(); virtual void vfn84(); virtual void vfn88(); virtual void vfn8c();
    virtual void vfn90(); virtual void vfn94(); virtual void vfn98(); virtual void vfn9c();
    virtual void vfnA0(); virtual void vfnA4(); virtual void vfnA8(); virtual void vfnAC();
    virtual void vfnB0(); virtual void vfnB4(); virtual void vfnB8(); virtual void vfnBC();
    virtual void vfnC0(); virtual void vfnC4(); virtual void vfnC8(); virtual void vfnCC();
    virtual void vfnD0(); virtual void vfnD4(); virtual void vfnD8();
    virtual float GetPersonalSpace();

    void AddMoveToPointAction(uint16_t nGroupId, CVector vDest, int32_t nArea, int32_t bRun, float f1, float f2, int32_t nParam4, int32_t nLast);
};

struct CGameObject {
    virtual void vfn00(); virtual void vfn04(); virtual void vfn08(); virtual void vfn0c();
    virtual void vfn10(); virtual void vfn14();
    virtual CCreature* AsCreature();

    int32_t CanAcceptAction();
    CGameArea* GetArea();
    CVector* GetPosition();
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
    int32_t StackPopFloat(float *pVal);
};

struct CGameObjectArray {
    uint8_t GetGameObjectRaw(const CObjectID &oid, CGameObject **ppObj);
    uint8_t GetGameObject(const CObjectID &oid, CGameObject **ppObj) { return GetGameObjectRaw(oid, ppObj); }
    CGameArea* GetAreaObjectRaw(const CObjectID &oid);
    CGameArea* GetAreaObject(const CObjectID &oid) { return GetAreaObjectRaw(oid); }
};

struct CServerApp {
    uint8_t m_pad00[0x9c];
    CVirtualMachine *m_pVM;
    CGameObjectArray *m_pObjectArray;
    CVirtualMachine *GetVM() { return m_pVM; }
    CGameObjectArray *GetObjectArray() { return m_pObjectArray; }
};

extern CServerApp *g_pApp;
extern uint8_t g_cObjectArraySuccess;

class CVirtualMachineCommands {
public:
    uint32_t m_nField00;
    int32_t m_bValidObjectRunScript;
    uint32_t m_oidObjectRunScript;

    int32_t ExecuteCommandActionMoveAwayFromLocation(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine *pVM = g_pApp->GetVM();
    CScriptLocation *pLoc;
    int32_t bRun = 0;
    float fMoveAwayRange;
    int32_t nParam4 = -1;

    if (!pVM->StackPopEngineStructure(2, (void **)&pLoc)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bRun)) {
        delete pLoc;
        return -100;
    }
    if (!pVM->StackPopFloat(&fMoveAwayRange)) {
        delete pLoc;
        return -100;
    }
    if (nParameters > 3) {
        if (!pVM->StackPopInteger(&nParam4)) {
            delete pLoc;
            return -100;
        }
    }

    if (m_bValidObjectRunScript == 1) {
        CGameObject *pObj;
        if (g_pApp->GetObjectArray()->GetGameObject(m_oidObjectRunScript, &pObj) == g_cObjectArraySuccess) {
            if (pObj->AsCreature() != 0 && pObj->CanAcceptAction() == 1) {
                CVector vLocPos = pLoc->GetPosition();
                CGameArea *pArea = g_pApp->GetObjectArray()->GetAreaObject(pLoc->GetAreaId());
                CActionResRef sUnused;
                if (pArea != 0 && pArea->AsArea() != 0 && pArea == pObj->GetArea()) {
                    if (VectorMagnitude(*pObj->GetPosition() - vLocPos) <= fMoveAwayRange) {
                        CCreature *pCreature = pObj->AsCreature();
                        CVector *pCurPos = pObj->GetPosition();
                        CVector vDest = pArea->ComputeAwayVector(
                            *pCurPos,
                            vLocPos,
                            fMoveAwayRange,
                            pCreature->GetPersonalSpace(),
                            m_oidObjectRunScript);
                        if (vDest != *pObj->GetPosition()) {
                            pObj->AsCreature()->AddMoveToPointAction(0xffff, vDest, -1, bRun, 0.0f, 0.0f, nParam4, -1);
                        }
                        int32_t nTen = 10;
                        pObj->AddAction(0x18, 0xfffe,
                            2, &pLoc->m_vPosition.x,
                            2, &pLoc->m_vPosition.y,
                            2, &pLoc->m_vPosition.z,
                            1, &bRun,
                            2, &fMoveAwayRange,
                            1, &nTen,
                            1, &nParam4);
                    }
                }
            }
        }
    }

    delete pLoc;
    return 0;
}
