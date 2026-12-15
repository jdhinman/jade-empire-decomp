// Function: je_game_0049c450
// Address:  0x0049c450 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:13:03.593Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c450
/*
 * Notes:
 * NWScript virtual machine command handler that pops a target object ID and an integer value from the VM stack, resolves the target server creature, and stores the integer at creature offset 0x4ec.
 * 
 * Role and subsystem: Part of CNWVirtualMachineCommands in the BioWare Aurora/Odyssey scripting engine (BioWare_GameLogic.cpp). Dispatched from the NWScript VM command table to mutate a 32-bit state field on a resolved server creature object.
 * 
 * Parameters and struct layout: Standard __thiscall VM command signature receiving nCommandId and nParameters (both unused, callee-cleaned via ret 0x8). Accesses g_pAppManager (VA 0x0076c924) for m_pVirtualMachine (+0x9c) and m_pServerExoApp (+0xa0). Writes nValue to CServerCreature::m_nScriptStateValue (+0x4ec).
 * 
 * Algorithm and edge cases: Initializes oidTarget to INVALID_OBJECT_ID (0xffffffff) and nValue to 0, then pops both from the VM via StackPopObject (0x00694ca0) and StackPopInteger (0x006948f0). If either pop fails, returns -100 (0xffffff9c, stack underflow error). Otherwise resolves the creature via CServerExoApp::GetCreatureByGameObjectId (0x004611b0); if non-null, writes nValue into offset 0x4ec, and returns 0 (success) regardless of whether the object lookup succeeded.
 * 
 * Compiler codegen: Caching m_pVirtualMachine in esi, inlining CAppManager::GetServerExoApp(), and binding uint32_t oidTarget to a const int32_t& parameter materializes the 4-byte temporary at [esp+0xc] with exact MSVC 7.1 register coloring (eax/ecx/edx) and 12-byte local frame (37/37 instructions).
 */

struct CServerCreature {
    unsigned char m_pad00[0x4ec];
    int32_t m_nScriptStateValue;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pOid);
    int32_t StackPopInteger(int32_t* pValue);
};

struct CServerExoApp {
    CServerCreature* GetCreatureByGameObjectId(const int32_t& oid);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() {
        return m_pServerExoApp;
    }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetCreatureValue(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetCreatureValue(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget = 0xffffffff;
    int32_t nValue = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CServerCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectId(oidTarget);
    if (pCreature != 0) {
        pCreature->m_nScriptStateValue = nValue;
    }

    return 0;
}
