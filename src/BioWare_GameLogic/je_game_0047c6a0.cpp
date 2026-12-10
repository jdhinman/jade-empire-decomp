// Function: je_game_0047c6a0
// Address:  0x0047c6a0 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:01:14.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c6a0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandApplyCreatureEffect (0x0047C6A0, 310 bytes, BioWare_GameLogic.cpp) is a NWScript VM command handler that pops two object IDs, a 3D vector, and three float parameters from the script stack, resolves the source object as a creature, and invokes its effect application method.
 * 
 * Parameters & Key Offsets:
 * - this (CNWVirtualMachineCommands*, ecx unused; ret 0x8).
 * - nCmdId (int32_t), nNumParams (int32_t): standard VM command dispatcher parameters.
 * - g_pAppManager (0x0076C924): +0x9C CVirtualMachine* (StackPopObject 0x00694CA0, StackPopVector 0x006949F0, StackPopFloat 0x006948F0, StackPushInteger 0x00694940), +0xA0 CServerExoApp* (GetGameObject 0x00461950).
 * - CNWSObject: vtable +0x3C AsCreature() -> CNWSCreature::ApplyScriptEffect (0x004AA580).
 * 
 * Algorithm & Side Effects:
 * 1. Default-initializes SVector3 vPos to (0, 0, 0) and pops oidSource, oidTarget, vPos, fArg1, fArg2, and fArg3 from g_pAppManager->m_pScriptVM, returning VM error -100 (0xFFFFFF9C) if any pop fails.
 * 2. Resolves oidSource via g_pAppManager->GetServerExoApp()->GetGameObject(oidSource). If the object exists and AsCreature() is non-null, calls AsCreature()->ApplyScriptEffect(fArg1, vPos, oidTarget, fArg2, fArg3).
 * 3. Pushes 0 onto the VM stack via StackPushInteger(0), returning 0 on success or -99 (0xFFFFFF9D) on stack overflow.
 * 
 * Codegen Details:
 * - Defining CExoObjectId with a converting constructor CExoObjectId(uint32_t) produces the temporary [esp+0xC] slot for GetGameObject(const CExoObjectId&) and the inline on-stack construction for ApplyScriptEffect; using inline GetServerExoApp() aligns the eax/edx scratch register phase across all 98 instructions.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CExoObjectId {
    uint32_t m_nId;
    CExoObjectId(uint32_t nId) : m_nId(nId) {}
};

class CNWSCreature {
public:
    void ApplyScriptEffect(float fArg1, SVector3 vPos, CExoObjectId oidTarget, float fArg2, float fArg3);
};

class CNWSObject {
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
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CNWSCreature* AsCreature();
};

class CServerExoApp {
public:
    CNWSObject* GetGameObject(const CExoObjectId& rObjId);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPopVector(SVector3* pOut);
    int32_t StackPopFloat(float* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pScriptVM;
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandApplyCreatureEffect(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandApplyCreatureEffect(int32_t nCmdId, int32_t nNumParams) {
    uint32_t oidSource;
    uint32_t oidTarget;
    SVector3 vPos;
    float fArg1;
    float fArg2;
    float fArg3;

    CVirtualMachine* pVM = g_pAppManager->m_pScriptVM;
    if (!pVM->StackPopObject(&oidSource) ||
        !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopVector(&vPos) ||
        !pVM->StackPopFloat(&fArg1) ||
        !pVM->StackPopFloat(&fArg2) ||
        !pVM->StackPopFloat(&fArg3)) {
        return -100;
    }

    CNWSObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidSource);
    if (pObj && pObj->AsCreature()) {
        pObj->AsCreature()->ApplyScriptEffect(fArg1, vPos, oidTarget, fArg2, fArg3);
    }

    return pVM->StackPushInteger(0) ? 0 : -99;
}
