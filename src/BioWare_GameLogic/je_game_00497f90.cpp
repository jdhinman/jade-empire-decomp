// Function: je_game_00497f90
// Address:  0x00497f90 (218 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:43:07.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497f90
/*
 * Notes:
 * CNWScriptCommandHandler::ExecuteSetTargetFocus implements an NWScript command with optional trailing parameters that configures target/camera focus in the BioWare Aurora game world (ret 0x8, 0x14-byte local stack frame).
 * 
 * At entry, it initializes default values nMode = 1 and nFlag = 0, then loads CVirtualMachine* from g_pGameApp->m_pScriptVM (+0x9c). It pops the required SObjectId target via StackPopObject(&objId), returning -100 (0xffffff9c) on stack underflow. Using nNumParams (second stack parameter, kept in edi), it conditionally pops optional parameters: when nNumParams > 1 it pops nMode via StackPopInteger; after defaulting fParam1 and fParam2 to -1.0f (0xbf800000), when nNumParams > 2 it pops both floats via StackPopFloat; and when nNumParams > 4 it pops nFlag via StackPopInteger. Any failed pop jumps to the shared inline -100 return epilogue.
 * 
 * Finally, it invokes g_pGameApp->m_pWorld (+0xa0)->SetTargetFocus(objId, nMode, 1, fParam1, fParam2, nFlag) and returns 0. Under MSVC 7.1 (/O2), declaring and initializing nMode and nFlag before loading pVM schedules both stack initializations ahead of StackPopObject's push ecx, while SObjectId's user-defined copy constructor emits the exact in-place stack argument construction (push ecx / mov eax, esp / mov [eax], ecx) across all 72 instructions.
 */

struct SObjectId {
    int m_nId;
    SObjectId() {}
    SObjectId(const SObjectId& rhs) { m_nId = rhs.m_nId; }
};

class CVirtualMachine {
public:
    int StackPopObject(SObjectId* pObjId);
    int StackPopInteger(int* pValue);
    int StackPopFloat(float* pValue);
};

class CGameWorld {
public:
    void SetTargetFocus(SObjectId objId, int nMode, int bActive, float fParam1, float fParam2, int nFlag);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pScriptVM;
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CNWScriptCommandHandler {
public:
    int ExecuteSetTargetFocus(int nCommandId, int nNumParams);
};

int CNWScriptCommandHandler::ExecuteSetTargetFocus(int nCommandId, int nNumParams) {
    SObjectId objId;
    int nMode = 1;
    int nFlag = 0;
    CVirtualMachine* pVM = g_pGameApp->m_pScriptVM;

    if (!pVM->StackPopObject(&objId)) {
        return -100;
    }
    if (nNumParams > 1 && !pVM->StackPopInteger(&nMode)) {
        return -100;
    }

    float fParam1 = -1.0f;
    float fParam2 = -1.0f;
    if (nNumParams > 2) {
        if (!pVM->StackPopFloat(&fParam1)) {
            return -100;
        }
        if (!pVM->StackPopFloat(&fParam2)) {
            return -100;
        }
    }

    if (nNumParams > 4 && !pVM->StackPopInteger(&nFlag)) {
        return -100;
    }

    g_pGameApp->m_pWorld->SetTargetFocus(objId, nMode, 1, fParam1, fParam2, nFlag);
    return 0;
}
