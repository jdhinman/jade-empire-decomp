// Function: je_game_00485e50
// Address:  0x00485e50 (508 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:17:59.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485e50
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetNearestObject (VA 0x00485e50, 508 bytes, BioWare_GameLogic.cpp, source vmachinecommands.cpp) implements both NWScript VM commands GetNearestObject (opcode 0xE3) and GetNearestObjectToLocation (opcode 0xE4), locating the nNth nearest game object of a requested object type within the target object's or location's area and pushing its object ID onto the script stack. Calling convention: __thiscall with CVirtualMachineCommands* this in ECX (unused after prologue), int nCommandId and int nParameters on the stack (ret 0x8, 0x20-byte local frame), returning int VM status in EAX (0 on success, -100 / 0xffffff9c on VM stack pop failure, -99 / 0xffffff9d on push failure). Struct layouts & globals: CAppManager (g_pAppManager) holds CVirtualMachine* m_pVM (+0x9c) and CObjectStorage* m_pObjectStorage (+0xa0). CExoBase (g_pExoBase) exposes CExoDebug* m_pcExoDebug (+0x08). CScriptLocation holds Vector3 m_vPosition (+0x00) and uint32_t m_oidArea (+0x18). CGameObject has virtual slot 11 (+0x2c) AsArea() returning CArea*, and packed uint32_t m_nObjectTypeField at +0x08 decoded via (field & g_nObjectTypeMask) >> g_nObjectTypeShift. Callees: CVirtualMachine::StackPopObject (0x00694ca0), StackPopEngineStructure (0x00694bd0, struct type 2 = location), StackPopInteger (0x006948f0), StackPushObject (0x00694cf0), operator delete (0x006b2306), CObjectStorage::GetGameObject (0x00461950), CGameObject::GetPosition (0x004123d0), CGameObject::GetArea (0x004d8180), and CArea::GetNearest (0x004ad720, passed fMaxDist=1e10f and uint8_t nNth). Edge cases & invariants: When opcode 0xE3 matches the target object's own object type, nNth is incremented by 1 to skip returning the target itself. When opcode 0xE4 receives a null CScriptLocation*, an assertion at line 0x2FD6 is logged before guarding the dereference; pLocation is always deleted on the nNth-pop error path and before querying CArea::GetNearest. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Declaring oidResult = 0xFFFFFFFF and oidTarget = 0xFFFFFFFF ahead of pArea = 0 and pTargetObj = 0 shifts the prologue register initialization schedule to the exact target sequence xor edi,edi; or ebp,0xffffffff; xor esi,esi, while inline CAppManager::GetObjectStorage() and non-POD CObjectId preserve all 167/167 instructions (stack_delta=0) for a 100% match.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

struct CObjectId {
    uint32_t m_id;
    CObjectId() {}
    CObjectId(uint32_t id) : m_id(id) {}
};

class CExoDebug {
public:
    void AssertLog(int nLine, const char* szFile, const char* szFunc);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
};
extern CExoBase* g_pExoBase;

class CScriptLocation {
public:
    Vector3 m_vPosition;
    unsigned char m_pad0C[0x0C];
    uint32_t m_oidArea;
    ~CScriptLocation();
};

class CArea {
public:
    CObjectId GetNearest(Vector3* pPos, int nObjectType, float fMaxDist, unsigned char nNth);
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28();
    virtual CArea* AsArea();

    unsigned char m_pad04[0x04];
    uint32_t m_nObjectTypeField;

    Vector3* GetPosition();
    CArea* GetArea();
};

class CObjectStorage {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopEngineStructure(int nStructType, void** ppOut);
    int StackPopObject(uint32_t* pOut);
    int StackPushObject(uint32_t oid);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVM;
    CObjectStorage* m_pObjectStorage;
    CObjectStorage* GetObjectStorage() { return m_pObjectStorage; }
};
extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetNearestObject(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetNearestObject(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    uint32_t oidResult = 0xFFFFFFFF;
    uint32_t oidTarget = 0xFFFFFFFF;
    CArea* pArea = 0;
    CGameObject* pTargetObj = 0;
    CScriptLocation* pLocation = 0;
    Vector3 vPos;
    vPos.x = 0.0f; vPos.y = 0.0f; vPos.z = 0.0f;
    int nObjectType;
    int nNth;

    if (nCommandId == 0xE3) {
        if (!pVM->StackPopObject(&oidTarget)) {
            return -100;
        }
    } else if (nCommandId == 0xE4) {
        if (!pVM->StackPopEngineStructure(2, (void**)&pLocation)) {
            return -100;
        }
    }

    if (!pVM->StackPopInteger(&nObjectType)) {
        return -100;
    }

    if (!pVM->StackPopInteger(&nNth)) {
        delete pLocation;
        return -100;
    }

    if (nCommandId == 0xE3) {
        pTargetObj = g_pAppManager->GetObjectStorage()->GetGameObject(CObjectId(oidTarget));
        if (pTargetObj != 0) {
            vPos = *pTargetObj->GetPosition();
            pArea = pTargetObj->GetArea();
        }
    } else {
        if (pLocation == 0) {
            g_pExoBase->m_pcExoDebug->AssertLog(0x2FD6, ".\\vmachinecommands.cpp", "CVirtualMachineCommands::ExecuteCommandGetNearestObject");
        }
        if (pLocation != 0) {
            vPos = pLocation->m_vPosition;
            CGameObject* pAreaObj = g_pAppManager->GetObjectStorage()->GetGameObject(CObjectId(pLocation->m_oidArea));
            if (pAreaObj != 0) {
                pArea = pAreaObj->AsArea();
            }
        }
    }

    delete pLocation;

    if (pArea != 0) {
        if (pTargetObj != 0 && ((pTargetObj->m_nObjectTypeField & g_nObjectTypeMask) >> g_nObjectTypeShift) == (uint32_t)nObjectType) {
            oidResult = pArea->GetNearest(&vPos, nObjectType, 1e10f, (unsigned char)(nNth + 1)).m_id;
        } else {
            oidResult = pArea->GetNearest(&vPos, nObjectType, 1e10f, (unsigned char)nNth).m_id;
        }
    }

    return pVM->StackPushObject(oidResult) ? 0 : -99;
}
