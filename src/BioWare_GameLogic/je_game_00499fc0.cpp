// Function: je_game_00499fc0
// Address:  0x00499fc0 (489 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:27:39.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499fc0
/*
 * Notes:
 * NWScript virtual machine command handler (CVirtualMachineCommands::ExecuteCommandDispatchClientAction) that pops 6 required and up to 2 optional script parameters and dispatches them to the client application manager.
 * 
 * Parameters & Key Offsets:
 * - nCommandId (int): NWScript command opcode (unused).
 * - nParameters (int): count of arguments pushed on the VM stack (6, 7, or 8).
 * - g_pAppGlobals+0x9c: CVirtualMachine* used to pop arguments.
 * - g_pAppGlobals+0xa0: CClientAppManager* with active client count at +0x1ec.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oidObject to g_oidInvalid (0xffffffff), constructs two local CExoString temporaries (SEH states 0 and 1), and defaults fParam6 and fParam7 to 1.0f.
 * 2. Pops object ID, two strings, and three integer flags via StackPopObject/StackPopString/StackPopInteger in a combined short-circuit check; returns -100 (0xffffff9c, VM stack underflow) on any failure.
 * 3. If nParameters > 6, pops fParam6 via StackPopFloat (returning -100 on failure); if nParameters > 7, pops and discards fParam7.
 * 4. When CClientAppManager::m_nActiveClientCount (+0x1ec, unsigned) > 0, forwards (&oidObject, sParam1, sParam2, bFlag3!=0, bFlag4!=0, bFlag5!=0, fParam6) to DispatchScriptCameraOrMovie, then returns 0.
 * 
 * Codegen Notes:
 * - Combining the first 6 stack pops into one || condition places the shared -100 return epilogue at function tail (before push edi), while the optional float pops share a separate mid-function epilogue (with pop edi), matching all 138 instructions and the 0x30-byte stack frame.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;

    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPopFloat(float* pfValue);
    int StackPopString(CExoString* psValue);
    int StackPopObject(unsigned int* poidValue);
};

class CClientAppManager {
public:
    unsigned char m_padHeader[0x1ec];
    unsigned int m_nActiveClientCount;

    void DispatchScriptCameraOrMovie(
        const unsigned int& oidObject,
        const CExoString& sParam1,
        const CExoString& sParam2,
        bool bFlag3,
        bool bFlag4,
        bool bFlag5,
        float fParam6);
};

class CAppGlobals {
public:
    unsigned char m_padHeader[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientAppManager* m_pClientApp;
};

extern CAppGlobals* g_pAppGlobals;
extern unsigned int g_oidInvalid;

class CVirtualMachineCommands {
public:
    int ExecuteCommandDispatchClientAction(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandDispatchClientAction(int nCommandId, int nParameters) {
    unsigned int oidObject = g_oidInvalid;
    CExoString sParam1;
    CExoString sParam2;
    int bFlag3;
    int bFlag4;
    int bFlag5;
    float fParam6 = 1.0f;
    float fParam7 = 1.0f;

    CVirtualMachine* pVM = g_pAppGlobals->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidObject) ||
        !pVM->StackPopString(&sParam1) ||
        !pVM->StackPopString(&sParam2) ||
        !pVM->StackPopInteger(&bFlag3) ||
        !pVM->StackPopInteger(&bFlag4) ||
        !pVM->StackPopInteger(&bFlag5)) {
        return -100;
    }

    if (nParameters > 6) {
        if (!pVM->StackPopFloat(&fParam6)) {
            return -100;
        }
        if (nParameters > 7) {
            if (!pVM->StackPopFloat(&fParam7)) {
                return -100;
            }
        }
    }

    CClientAppManager* pClientApp = g_pAppGlobals->m_pClientApp;
    if (pClientApp->m_nActiveClientCount > 0) {
        pClientApp->DispatchScriptCameraOrMovie(
            oidObject,
            sParam1,
            sParam2,
            bFlag3 != 0,
            bFlag4 != 0,
            bFlag5 != 0,
            fParam6);
    }

    return 0;
}
