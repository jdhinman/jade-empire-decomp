// Function: je_game_00485b00
// Address:  0x00485b00 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:45:57.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485b00
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCurrentEnergy (0x00485b00, 195 bytes) is an NWScript virtual machine command handler in BioWare's Aurora Engine that retrieves a world object's truncated floating-point resource/energy attribute at offset +0x490 and pushes it onto the VM stack as a float.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused directly because operands are popped from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) and g_pGameApp->m_pServer (+0xa0).
 * - Resolves the popped 32-bit object ID via CGameServer::GetGameObject(const CObjectID&) (0x00461950), then downcasts via CGameObject::AsWorldObject() (vtable slot 6, +0x18).
 * - Reads float CWorldObject::m_fCurrentEnergy at +0x490 (adjacent to m_fCurrentHealth at +0x478 and m_fMaxHealth at +0x48c).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes fResult = 0.0f and pops a target object ID via CVirtualMachine::StackPopObject (0x00694ca0); returns -100 on stack underflow/type mismatch.
 * 2. Looks up the CGameObject* from the server object registry. If non-null and AsWorldObject() returns non-null, reads the float at +0x490, truncates it to a signed 32-bit integer, and converts back to float: fResult = (float)(int)pObj->AsWorldObject()->m_fCurrentEnergy. If AsWorldObject() is null, explicitly resets fResult to 0.0f.
 * 3. Pushes fResult via CVirtualMachine::StackPushFloat (0x006949c0) and returns 0 on success or -99 on push failure.
 * 
 * Codegen Notes:
 * Calling AsWorldObject() twice without caching matches the redundant vtable +0x18 call, while compiling with /G7 emits inline x87 control-word truncation (fnstcw / or ah, 0xc / fldcw / fistp / fldcw) followed by fild/fstp for the (float)(int) conversion.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CWorldObject {
    uint8_t m_pad00[0x490];
    float m_fCurrentEnergy; // +0x490
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual void V03(); virtual void V04(); virtual void V05();
    virtual CWorldObject* AsWorldObject(); // +0x18 (slot 6)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
    int StackPushFloat(float fValue);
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
    int ExecuteCommandGetCurrentEnergy(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetCurrentEnergy(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    float fResult = 0.0f;
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (pObj != 0) {
        if (pObj->AsWorldObject() != 0) {
            fResult = (float)(int)pObj->AsWorldObject()->m_fCurrentEnergy;
        } else {
            fResult = 0.0f;
        }
    }

    if (!pVM->StackPushFloat(fResult)) {
        return -99;
    }
    return 0;
}
