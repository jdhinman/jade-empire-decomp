// Function: je_game_00485780
// Address:  0x00485780 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:55:03.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485780
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetPlaceableState (0x00485780, 199 bytes) is a shared NWScript virtual machine command handler (from .\vmachinecommands.cpp, line 0x2dc9) servicing command IDs 0x219 and 0x21A to query an integer state field at +0x438 on a placeable/interactive object.
 * 
 * Parameters & Key Offsets:
 * - Takes int nCommandId (expected to be 0x219 or 0x21A) and int nParameters (unused directly).
 * - On unexpected command IDs, asserts via g_pExoBase->m_pDebug (+0x08)->WriteAssert(0x2dc9, ".\\vmachinecommands.cpp", "Gack! Unknown CommandId!") (0x005a3290).
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) and g_pGameApp->m_pServer (+0xa0).
 * - Resolves the popped 32-bit object ID via CGameServer::GetGameObject(const CObjectID&) (0x00461950), downcasts via CGameObject::AsPlaceable() (vtable slot 15, +0x3c), and reads int m_nState (+0x438).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and validates that nCommandId is 0x219 or 0x21A, logging a debug assertion otherwise.
 * 2. Pops oidTarget via CVirtualMachine::StackPopObject (0x00694ca0); returns -100 on stack error.
 * 3. Looks up pObj in the server registry. For either command 0x219 or 0x21A, resets nResult = 0 and, if pObj and pObj->AsPlaceable() are non-null, reads pObj->AsPlaceable()->GetState() (+0x438).
 * 4. Pushes nResult via CVirtualMachine::StackPushInteger (0x00694940), returning 0 on success or -99 on push failure.
 * 
 * Codegen Notes:
 * Writing separate `if (nCommandId == 0x219) ... else if (nCommandId == 0x21A) ...` branches with inline `GetState()` causes MSVC 7.1 to tail-merge the identical bodies while assigning nCommandId to ebx, nResult to edi, and pObj to esi across all 68 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    uint32_t m_nID;
    CObjectID(uint32_t nID) : m_nID(nID) {}
};

struct CPlaceableObject {
    uint8_t m_pad00[0x438];
    int m_nState; // +0x438
    int GetState() const { return m_nState; }
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual CPlaceableObject* AsPlaceable(); // +0x3c (slot 15)
};

struct CVirtualMachine {
    int StackPopObject(uint32_t* pOid);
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
    int ExecuteCommandGetPlaceableState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetPlaceableState(int nCommandId, int nParameters) {
    (void)nParameters;

    int nResult = 0;
    if (nCommandId != 0x219 && nCommandId != 0x21A) {
        g_pExoBase->m_pDebug->WriteAssert(0x2DC9, ".\\vmachinecommands.cpp", "Gack! Unknown CommandId!");
    }

    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();
    uint32_t oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CGameObject* pObj = g_pGameApp->GetServer()->GetGameObject(CObjectID(oidTarget));
    if (nCommandId == 0x219) {
        nResult = 0;
        if (pObj != 0 && pObj->AsPlaceable() != 0) {
            nResult = pObj->AsPlaceable()->GetState();
        }
    } else if (nCommandId == 0x21A) {
        nResult = 0;
        if (pObj != 0 && pObj->AsPlaceable() != 0) {
            nResult = pObj->AsPlaceable()->GetState();
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
