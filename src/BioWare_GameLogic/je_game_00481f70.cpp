// Function: je_game_00481f70
// Address:  0x00481f70 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:40:15.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481f70
/*
 * Notes:
 * Command handler for the NWScript command that sets a creature's pitch (head tilt) angle. It pops an object id and a float angle from the VM stack (the angle starts at -45.0f so a failed float pop leaves that default), resolves the object through the game server's object table, and when the object virtual-casts to a creature, writes the angle into the creature's animation data at +0x1B8 -> +0x54. Return convention: 0 on the normal path, -100 when either stack pop fails, and -99 when pushing the integer result back to the stack fails. Register map: ebx keeps the CVirtualMachine pointer live across all three stack calls, edi keeps the script result (0 or 1), esi keeps the resolved game object; the object id lives in a stack slot and is copied into a temporary CObjectID for the server lookup. Codegen note for future modders: MSVC .NET 2003 only reproduces the ebx/edi split when the second virtual AsCreature() call result is bound to a named local (CCreatureObject* pCreature). With a direct chained call the allocator swaps pVM into edi and the result into ebx (88.14%), and adding a redundant nResult=0 inside the branch instead produces an extra xor (98.33%). The named local adds a coalesced def/use node without emitting an instruction, which confirms the vertex ordering rather than the instruction count is what c2 keys on here.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CCreatureAnimData {
    uint8_t m_pad00[0x54];
    float m_fPitchAngle; // +0x54
};

struct CCreatureObject {
    uint8_t m_pad00[0x1B8];
    CCreatureAnimData* m_pAnimData; // +0x1B8
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual CCreatureObject* AsCreature(); // +0x24 (slot 9)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPopFloat(float* pfValue);
    int StackPushInteger(int nValue);
};

struct CGameServer {
    CGameObject* GetGameObject(const CObjectID& oidObject);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CGameServer* m_pServer;             // +0xA0

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetCreaturePitch(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetCreaturePitch(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    uint32_t oidTarget;
    float fAngle = -45.0f;
    int nResult = 0;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fAngle)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0) {
        if (pObj->AsCreature() != 0) {
            CCreatureObject* pCreature = pObj->AsCreature();
            pCreature->m_pAnimData->m_fPitchAngle = fAngle;
            nResult = 1;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
