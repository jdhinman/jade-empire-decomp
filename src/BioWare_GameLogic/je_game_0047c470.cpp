// Function: je_game_0047c470
// Address:  0x0047c470 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:47:32.100Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c470
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionWait (0x0047c470, 206 B) implements the NWScript ActionWait(float fSeconds) VM command handler in Jade Empire's scripting command table.
 * 
 * Parameters & Layout:
 * - this (CNWVirtualMachineCommands*): holds m_bValidObjectRunScript at +0x04 and m_oidObjectRunScript (CObjectID, 4 bytes) at +0x08.
 * - nCommandId, nParameters: standard VM command handler arguments (unused, callee-cleaned ret 0x8).
 * - Global g_pAppManager (0x0076c924): provides CVirtualMachine* at +0x9C and CGameObjectArray* at +0xA0.
 * 
 * Algorithm & Side Effects:
 * 1. Pops a single float duration argument (fDuration) from the NWScript VM stack via CVirtualMachine::StackPopFloat (0x00694ca0). On stack underflow/type mismatch, returns VM error code -100 (0xFFFFFF9C).
 * 2. Checks m_bValidObjectRunScript == 1; if true, copies m_oidObjectRunScript into a local CObjectID and resolves the target CGameObject* through CGameObjectArray::GetGameObject (0x00461950).
 * 3. Verifies the object is non-null, passes the virtual type check at vtable slot +0x18 (AsObject), accepts actions (0x004d8180), and has a ready action queue (0x00479bc0).
 * 4. Enqueues action ID 10 (wait) with group ID 0xFFFF via CGameObject::AddAction (0x00479be0), passing param 1 as type 3 (float) pointing to fDuration, param 2 as type 1 (int) pointing to nWaitFlag = 1, and zeroing the remaining 10 parameter type/pointer pairs.
 * 5. Returns 0 (VM command success) regardless of whether the object check succeeded.
 * 
 * Codegen Notes:
 * - Caching CVirtualMachine* pVM before initializing nWaitFlag = 1 and staging CGameObjectArray* pObjArray after copying oid aligns MSVC 7.1's scratch register allocator (eax/ecx/edx) and defers the nWaitFlag store past the push of &fDuration, producing an exact 74/74 byte match with a 0x0C-byte local frame.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pfValue);
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameObject* AsObject();

    int CanAcceptActions();
    int IsActionQueueReady();
    void AddAction(
        uint32_t nActionId, uint16_t nGroupId,
        uint32_t nParamType1, void* pParam1,
        uint32_t nParamType2, void* pParam2,
        uint32_t nParamType3, void* pParam3,
        uint32_t nParamType4, void* pParam4,
        uint32_t nParamType5, void* pParam5,
        uint32_t nParamType6, void* pParam6,
        uint32_t nParamType7, void* pParam7,
        uint32_t nParamType8, void* pParam8,
        uint32_t nParamType9, void* pParam9,
        uint32_t nParamType10, void* pParam10,
        uint32_t nParamType11, void* pParam11,
        uint32_t nParamType12, void* pParam12
    );
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectID* pOid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;  // +0x9C
    CGameObjectArray* m_pObjectArray;    // +0xA0
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    uint32_t m_nPad00;
    int m_bValidObjectRunScript;       // +0x04
    CObjectID m_oidObjectRunScript;    // +0x08

    int ExecuteCommandActionWait(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandActionWait(int nCommandId, int nParameters) {
    float fDuration;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nWaitFlag = 1;

    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }

    if (m_bValidObjectRunScript == 1) {
        CObjectID oid = m_oidObjectRunScript;
        CGameObjectArray* pObjArray = g_pAppManager->m_pObjectArray;
        CGameObject* pObj = pObjArray->GetGameObject(&oid);
        if (pObj != 0 && pObj->AsObject() != 0 && pObj->CanAcceptActions() && pObj->IsActionQueueReady()) {
            pObj->AddAction(
                10, 0xFFFF,
                3, &fDuration,
                1, &nWaitFlag,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0
            );
        }
    }

    return 0;
}
