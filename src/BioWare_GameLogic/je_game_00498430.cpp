// Function: je_game_00498430
// Address:  0x00498430 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:38:53.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498430
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandVectorEffect implements an NWScript virtual machine command handler that pops a 3D vector, two floats, and one required plus one optional integer flag from the VM stack, then forwards the parameters to the server's client effect dispatcher.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands* (unused inside this handler).
 * - nCommandId ([esp+4]): int32_t script command ID.
 * - nParameters ([esp+8]): int32_t argument count (4 or 5; when 5, a second integer flag is popped).
 * - Global CAppManager* g_pAppManager provides CVirtualMachine* m_pVirtualMachine at +0x9C and CServerExoApp* m_pServerExoApp at +0xA0.
 * - CServerExoApp stores unsigned client count m_nClientCount (uint32_t) at +0x1EC and returns CClientEffectDispatcher* from GetEffectDispatcher().
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes local vOrigin (CFloatVec3) and integer flags nFlag1, nFlag2 while leaving fParam1 and fParam2 uninitialized.
 * 2. Pops vOrigin (StackPopVector), fParam1, fParam2 (StackPopFloat), nFlag1 (StackPopInteger), and when nParameters == 5, nFlag2 (StackPopInteger) in a single short-circuiting disjunction; any failure returns VM error code -100 (0xFFFFFF9C).
 * 3. If g_pAppManager->m_pServerExoApp->m_nClientCount > 0, invokes pServer->GetEffectDispatcher()->DispatchVectorEffect(vOrigin, fParam1, fParam2, nFlag1 != 0, nFlag2 != 0), passing vOrigin by value (12 bytes on stack).
 * 4. Returns 0 on success.
 * 
 * Codegen Details:
 * Combining all five StackPop checks into one compound || expression places the shared return -100 block at the function tail after return 0, matching all 76 instructions and all 28 bytes of stack slots identically.
 */

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

class CVirtualMachine {
public:
    int32_t StackPopVector(CFloatVec3* pOut);
    int32_t StackPopFloat(float* pOut);
    int32_t StackPopInteger(int32_t* pOut);
};

class CClientEffectDispatcher {
public:
    void DispatchVectorEffect(CFloatVec3 vOrigin, float fParam1, float fParam2, int32_t bFlag1, int32_t bFlag2);
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x1EC];
    uint32_t m_nClientCount;

    CClientEffectDispatcher* GetEffectDispatcher();
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandVectorEffect(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandVectorEffect(int32_t nCommandId, int32_t nParameters) {
    CFloatVec3 vOrigin;
    vOrigin.x = 0.0f;
    vOrigin.y = 0.0f;
    vOrigin.z = 0.0f;
    float fParam1;
    float fParam2;
    int32_t nFlag1 = 0;
    int32_t nFlag2 = 0;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopVector(&vOrigin) ||
        !pVM->StackPopFloat(&fParam1) ||
        !pVM->StackPopFloat(&fParam2) ||
        !pVM->StackPopInteger(&nFlag1) ||
        (nParameters == 5 && !pVM->StackPopInteger(&nFlag2))) {
        return -100;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->m_nClientCount > 0) {
        pServer->GetEffectDispatcher()->DispatchVectorEffect(
            vOrigin,
            fParam1,
            fParam2,
            nFlag1 != 0,
            nFlag2 != 0
        );
    }

    return 0;
}
