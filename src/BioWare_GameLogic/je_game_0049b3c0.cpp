// Function: je_game_0049b3c0
// Address:  0x0049b3c0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:23:20.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b3c0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetObjectFlag (0x0049b3c0, 146 bytes) implements an NWScript virtual machine command that pops a target object ID and boolean integer flag from the VM stack and sets or clears bit 0x40 in the resolved CGameObject's flag bitmask at offset +0x04.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int), nParameters (int): Standard VM command handler parameters (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * - CGameObject::m_nFlags (+0x04): 32-bit object state bitmask; bit 6 (0x40) is toggled by this command.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local oid = 0xffffffff (OBJECT_INVALID) and bEnable = 0.
 * 2. Pops oid via StackPopObject(&oid) (0x00694ca0) and bEnable via StackPopInteger(&bEnable) (0x006948f0); if either fails, returns VM error -100 (0xffffff9c).
 * 3. Resolves oid via g_pAppManager->m_pServerExoApp->GetGameObject(&oidLookup) (0x00461950).
 * 4. If the object exists, sets bit 0x40 when bEnable != 0 or clears it (&= ~0x40) when bEnable == 0.
 * 5. Returns 0.
 * 
 * Compiler & Codegen Notes:
 * - Keeps esi=0 across the function for initializing bEnable, null-checking pObj, testing bEnable, and returning 0; tail-duplicates the return-0 epilogue for the else branch.
 */

#include "je_common.h"

struct CGameObject {
    unsigned char m_pad00[0x04];
    unsigned int m_nFlags;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPopObject(unsigned long* pOut);
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetObjectFlag(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetObjectFlag(int nCommandId, int nParameters) {
    unsigned long oid = 0xffffffff;
    int bEnable = 0;
    int nRet = 0;
    if (g_pAppManager->GetVirtualMachine()->StackPopObject(&oid) &&
        g_pAppManager->GetVirtualMachine()->StackPopInteger(&bEnable)) {
        unsigned long oidLookup = oid;
        CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(&oidLookup);
        if (pObj != 0) {
            if (bEnable != 0) {
                pObj->m_nFlags |= 0x40;
            } else {
                pObj->m_nFlags &= ~0x40;
            }
        }
    } else {
        nRet = -100;
    }
    return nRet;
}
