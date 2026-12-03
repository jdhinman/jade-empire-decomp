// Function: je_game_00496ad0
// Address:  0x00496ad0 (620 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T03:39:10.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496ad0
/*
 * Notes:
 * NWScript virtual machine command handler in CNWVirtualMachineCommands that pops 6 required parameters (two integers, one CExoString, two integers, and one CResRef string) plus optional extended parameters when nNumArgs > 6 (an integer, a 3D CVector, an integer, and a second CVector) and when nNumArgs > 10 (a boolean flag integer and a secondary CResRef string). If any stack pop fails, it unwinds the three local CExoString instances and returns VM error code -100 (0xFFFFFF9C). On success, it dispatches to CGuiMgr::ShowDialog on the GUI manager at g_pEngine+0xB4, constructing two 16-byte CResRef values by value on the call stack and substituting an empty CResRef("") for the trailing resource reference when the nArg10 flag is zero. Useful for script modders checking exact argument counts, optional parameter thresholds (>6 and >10), and default zero-vector behavior for this script command.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    uint32_t m_data[4];
    CResRef(const CExoString& sStr);
    CResRef(const char* szStr);
};

struct CVector {
    float x;
    float y;
    float z;
};

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPopString(CExoString* pOut);
    int32_t StackPopVector(CVector* pOut);
};

struct CGuiMgr {
    void ShowDialog(
        int32_t nArg0,
        int32_t nArg1,
        const CExoString& sArg2,
        int32_t nArg3,
        int32_t nArg4,
        CResRef rArg5,
        int32_t nArg6,
        const CVector& vArg7,
        int32_t nArg8,
        const CVector& vArg9,
        int32_t nZero,
        CResRef rArg11
    );
};

struct CEngineHolder {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    uint8_t m_pad1[0xb4 - 0xa0];
    CGuiMgr* m_pGuiMgr;
};

extern CEngineHolder* g_pEngine;

struct CNWVirtualMachineCommands {
    int32_t ExecuteCommandShowDialog(int32_t nCommandId, int32_t nNumArgs);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandShowDialog(int32_t nCommandId, int32_t nNumArgs) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;

    int32_t nArg0;
    int32_t nArg1;
    CExoString sArg2;
    int32_t nArg3;
    int32_t nArg4;
    CExoString sArg5;
    int32_t nArg6;
    CVector vArg7 = { 0.0f, 0.0f, 0.0f };
    int32_t nArg8;
    CVector vArg9 = { 0.0f, 0.0f, 0.0f };
    nArg6 = 0;
    nArg8 = 0;
    CExoString sArg11("");
    int32_t nArg10 = 0;

    int32_t bOk =
        pVM->StackPopInteger(&nArg0) &&
        pVM->StackPopInteger(&nArg1) &&
        pVM->StackPopString(&sArg2) &&
        pVM->StackPopInteger(&nArg3) &&
        pVM->StackPopInteger(&nArg4) &&
        pVM->StackPopString(&sArg5);

    if (bOk && nNumArgs > 6) {
        bOk =
            pVM->StackPopInteger(&nArg6) &&
            pVM->StackPopVector(&vArg7) &&
            pVM->StackPopInteger(&nArg8) &&
            pVM->StackPopVector(&vArg9);
        if (bOk && nNumArgs > 10) {
            if (!pVM->StackPopInteger(&nArg10) ||
                !pVM->StackPopString(&sArg11)) {
                return -100;
            }
        }
    }

    if (!bOk) {
        return -100;
    }

    if (nArg10 != 0) {
        CGuiMgr* pGui = g_pEngine->m_pGuiMgr;
        pGui->ShowDialog(
            nArg0, nArg1, sArg2, nArg3, nArg4, sArg5,
            nArg6, vArg7, nArg8, vArg9, 0, sArg11
        );
        return 0;
    } else {
        CGuiMgr* pGui = g_pEngine->m_pGuiMgr;
        pGui->ShowDialog(
            nArg0, nArg1, sArg2, nArg3, nArg4, sArg5,
            nArg6, vArg7, nArg8, vArg9, 0, ""
        );
        return 0;
    }
}
