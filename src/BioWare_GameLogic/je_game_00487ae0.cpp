// Function: je_game_00487ae0
// Address:  0x00487ae0 (807 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:24:10.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487ae0
/*
 * Notes:
 * CScriptCommands::ExecuteGetAreaEnvironment (0x00487ae0) is an NWScript virtual machine command handler in the BioWare Aurora scripting subsystem that reads environmental and lighting/fog parameters from a target CArea's CAreaEnvironment block and pushes the requested value onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - nCommandID (int, [esp+0x14]): Script command opcode spanning dense range 0x3bf..0x3c8 (959..968).
 * - nNumParams (int): Parameter count passed by the command dispatcher (unused inside this handler).
 * - CAppManager (+0x9c CVirtualMachine*, +0xa0 CModuleManager*): Global application manager holding the active script VM and object registry.
 * - CGameObject vtable +0x24: Virtual downcast AsArea() returning CArea* or NULL.
 * - CArea +0x1b8: Pointer to CAreaSettings, which embeds CAreaEnvironment at +0x58.
 * - CAreaEnvironment fields: 9 scalar floats at +0x0c, +0x10, +0x14, +0x18, +0x28, +0x2c, +0x30, +0x3c, +0x40 (cases 0x3bf..0x3c2, 0x3c4..0x3c8), and a 3-float CVector at +0x1c (case 0x3c3).
 * 
 * Algorithm & Side Effects:
 * 1. Pops an object ID from CVirtualMachine via StackPopObject; returns -100 (0xffffff9c) on stack underflow.
 * 2. Wraps the popped ID in a CObjectID and queries CModuleManager::GetObjectByID.
 * 3. If the returned CGameObject is non-null and AsArea() succeeds, fetches &AsArea()->m_pSettings->m_env and dispatches on nCommandID via a 10-entry dense jump table (add ecx, -0x3bf; cmp ecx, 9).
 * 4. Pushes the selected float via StackPushFloat or vector pointer via StackPushVector; returns -99 (0xffffff9d) if pushing fails, or 0 on success, invalid/non-area object, or out-of-range opcode.
 * 
 * Compiler Codegen Notes:
 * Using the inline accessor g_pAppManager->GetModMgr() causes MSVC 7.1 to evaluate m_pModMgr into ecx and store oid before pushing edi, matching the exact prologue schedule and scratch-register phase through the vtable calls and 10-case switch. Assigning the push return value to a shared BOOL bPushed (with default returning 0 directly) enables tail-merging all nine StackPushFloat calls into a single shared call site and a single test eax, eax error epilogue.
 */

typedef int BOOL;

struct CObjectID {
    unsigned int m_uID;
};

struct CVector {
    float x;
    float y;
    float z;
};

struct CAreaEnvironment {
    unsigned char m_pad00[0x0c];
    float m_fField0C;
    float m_fField10;
    float m_fField14;
    float m_fField18;
    CVector m_vField1C;
    float m_fField28;
    float m_fField2C;
    float m_fField30;
    unsigned char m_pad34[0x08];
    float m_fField3C;
    float m_fField40;
};

struct CAreaSettings {
    unsigned char m_pad00[0x58];
    CAreaEnvironment m_env;
};

struct CArea {
    unsigned char m_pad00[0x1b8];
    CAreaSettings* m_pSettings;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual CArea* AsArea();
};

struct CVirtualMachine {
    BOOL StackPopObject(unsigned int* puObjID);
    BOOL StackPushFloat(float fVal);
    BOOL StackPushVector(CVector* pvVal);
};

struct CModuleManager {
    CGameObject* GetObjectByID(CObjectID* pID);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CModuleManager* m_pModMgr;
    CModuleManager* GetModMgr() { return m_pModMgr; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int ExecuteGetAreaEnvironment(int nCommandID, int nNumParams);
};

int CScriptCommands::ExecuteGetAreaEnvironment(int nCommandID, int nNumParams)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    unsigned int uObjID;
    if (!pVM->StackPopObject(&uObjID)) {
        return -100;
    }

    CObjectID oid;
    oid.m_uID = uObjID;
    CGameObject* pObj = g_pAppManager->GetModMgr()->GetObjectByID(&oid);
    if (pObj != 0 && pObj->AsArea() != 0) {
        CAreaEnvironment* pEnv = &pObj->AsArea()->m_pSettings->m_env;
        BOOL bPushed;
        switch (nCommandID) {
        case 0x3bf:
            bPushed = pVM->StackPushFloat(pEnv->m_fField0C);
            break;
        case 0x3c0:
            bPushed = pVM->StackPushFloat(pEnv->m_fField10);
            break;
        case 0x3c1:
            bPushed = pVM->StackPushFloat(pEnv->m_fField14);
            break;
        case 0x3c2:
            bPushed = pVM->StackPushFloat(pEnv->m_fField18);
            break;
        case 0x3c3:
            bPushed = pVM->StackPushVector(&pEnv->m_vField1C);
            break;
        case 0x3c4:
            bPushed = pVM->StackPushFloat(pEnv->m_fField28);
            break;
        case 0x3c5:
            bPushed = pVM->StackPushFloat(pEnv->m_fField2C);
            break;
        case 0x3c6:
            bPushed = pVM->StackPushFloat(pEnv->m_fField30);
            break;
        case 0x3c7:
            bPushed = pVM->StackPushFloat(pEnv->m_fField3C);
            break;
        case 0x3c8:
            bPushed = pVM->StackPushFloat(pEnv->m_fField40);
            break;
        default:
            return 0;
        }
        if (!bPushed) {
            return -99;
        }
    }

    return 0;
}
