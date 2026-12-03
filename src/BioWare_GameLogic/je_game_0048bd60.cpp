// Function: je_game_0048bd60
// Address:  0x0048bd60 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:53:53.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bd60
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandQueryRes implements a two-argument NWScript virtual machine command handler taking a string resource name and a float parameter and returning an integer result. It fetches CVirtualMachine from g_pApp->m_pVM (+0x9c), default-constructs a 12-byte CExoString under an EH guard (state 0), and pops sName via StackPopString and fVal via StackPopFloat, returning -100 (0xffffff9c, stack underflow error) if either pop fails. It then constructs a 16-byte local CResRef(sName) (whose embedded char[16] triggers a /GS security cookie) while preserving fVal on the stack, passes (resRef, fVal) to the cdecl helper QueryResHelper, and pushes the resulting integer onto the VM stack via StackPushInteger, returning -99 (0xffffff9d) if the push fails or 0 on success.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];
    CResRef(const CExoString& sName);
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pVal);
    int32_t StackPopFloat(float* pVal);
    int32_t StackPushInteger(int32_t nVal);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CApp* g_pApp;
extern int32_t QueryResHelper(const CResRef& resRef, float fVal);

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandQueryRes(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandQueryRes(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pApp->m_pVM;
    CExoString sName;
    float fVal;
    if (!pVM->StackPopString(&sName) || !pVM->StackPopFloat(&fVal)) {
        return -100;
    }
    float fArg = fVal;
    CResRef resRef(sName);
    int32_t nResult = QueryResHelper(resRef, fArg);
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
