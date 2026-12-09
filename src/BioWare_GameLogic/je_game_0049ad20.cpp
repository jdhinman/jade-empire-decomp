// Function: je_game_0049ad20
// Address:  0x0049ad20 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:03:33.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049ad20
/*
 * Notes:
 * Function: CNWVirtualMachineCommands::ExecuteCommandRemoveTemporaryStyle(int nCommandId, int nParameters)
 * Subsystem: NWScript Virtual Machine / Creature Combat Style Commands (vmachinecommands.cpp)
 * 
 * Role: Implements the NWScript VM command that pops a creature object ID and a martial-arts style ID from the script stack, asserts that the creature is not currently in combat, and removes the temporary style when the creature is out of combat and the style ID is non-negative.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CNWVirtualMachineCommands.
 * - nCommandId, nParameters (int): Standard VM command dispatch arguments.
 * - Global g_pGameApp (0x0076c924):
 *   - +0x9c: CVirtualMachine* m_pVirtualMachine (StackPopObject at 0x00694ca0, StackPopInteger at 0x006948f0).
 *   - +0xa0: CClientExoApp* m_pClientApp (GetCreatureById(const CObjectID&) at 0x004611b0).
 * - Global g_pExoBase (0x0076c588) -> +0x08 (CExoDebug*, Assert at 0x005a3290).
 * - CGameCreature:
 *   - +0x588: int m_bInCombat (non-zero while creature is engaged in combat).
 *   - RemoveTemporaryStyle(int) at 0x004bd8e0.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nReturnCode = 0 and nObjId = 0xFFFFFFFF; pops nObjId via StackPopObject (setting nReturnCode = -100 on failure).
 * 2. Initializes nStyleId = -1; pops nStyleId via StackPopInteger (setting nReturnCode = -100 on failure).
 * 3. If nObjId != 0xFFFFFFFF, resolves pCreature = GetCreatureById(CObjectID(nObjId)).
 * 4. If pCreature is non-NULL: asserts at vmachinecommands.cpp line 0x6caf ("Can not remove temporary style from a creature while it is in combat") when m_bInCombat is set; if !m_bInCombat && nStyleId >= 0, calls pCreature->RemoveTemporaryStyle(nStyleId).
 * 5. Returns nReturnCode (0 or -100).
 * 
 * Compiler Notes:
 * Accessing m_pVirtualMachine and m_pClientApp via inline GetVM() and GetClientApp() getters reproduces the exact eax/edx scratch register phase across all three g_pGameApp dereferences, and keeping -1 in esi shares the constant across nObjId, nStyleId, and the OBJECT_INVALID check.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    unsigned int m_nId;
    CObjectID(unsigned int nId) : m_nId(nId) {}
};

struct CGameCreature {
    unsigned char m_pad000[0x588];
    int m_bInCombat;

    void RemoveTemporaryStyle(int nStyleId);
};

struct CClientExoApp {
    CGameCreature* GetCreatureById(const CObjectID& oid);
};

struct CVirtualMachine {
    int StackPopInteger(int* pOut);
    int StackPopObject(unsigned int* pOut);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientApp;

    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CClientExoApp* GetClientApp() { return m_pClientApp; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandRemoveTemporaryStyle(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandRemoveTemporaryStyle(int nCommandId, int nParameters) {
    int nReturnCode = 0;
    unsigned int nObjId = 0xFFFFFFFF;

    if (!g_pGameApp->GetVM()->StackPopObject(&nObjId)) {
        nReturnCode = -100;
    }

    int nStyleId = -1;
    if (!g_pGameApp->GetVM()->StackPopInteger(&nStyleId)) {
        nReturnCode = -100;
    }

    if (nObjId != 0xFFFFFFFF) {
        CGameCreature* pCreature = g_pGameApp->GetClientApp()->GetCreatureById(CObjectID(nObjId));
        if (pCreature) {
            if (pCreature->m_bInCombat) {
                g_pExoBase->m_pExoDebug->Assert(0x6caf, ".\\vmachinecommands.cpp", "Can not remove temporary style from a creature while it is in combat");
            }
            if (!pCreature->m_bInCombat && nStyleId >= 0) {
                pCreature->RemoveTemporaryStyle(nStyleId);
            }
        }
    }

    return nReturnCode;
}
