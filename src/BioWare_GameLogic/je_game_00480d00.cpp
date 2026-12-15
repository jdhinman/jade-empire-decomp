// Function: je_game_00480d00
// Address:  0x00480d00 (430 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:29:49.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480d00
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandFloatToString(int nCommandId, int nParameters) implements the NWScript FloatToString(float fFloat, int nWidth=18, int nDecimals=9) VM command in BioWare_GameLogic. It uses __thiscall (this in ECX, unused) with two unused stack parameters (ret 0x8) and accesses the active CVirtualMachine via g_pAppManager->m_pVirtualMachine (+0x9C).
 * 
 * Algorithm and edge cases:
 * 1. Pops fValue via StackPopFloat(), nWidth via StackPopInteger(), and nDecimals via StackPopInteger(). Any pop failure returns -100 (0xFFFFFF9C, VM_ERROR_STACK_UNDERFLOW).
 * 2. Clamps nWidth to [0, 18] (values >= 18 become 18; negative values become 0) and nDecimals to [0, 9] (values >= 10 become 9; negative values become 0).
 * 3. Builds a printf format string in CExoString sFormat using "%%%2d.%02df" if nWidth >= 10, otherwise "%%%1d.%02df".
 * 4. Formats (double)fValue into CExoString sResult via variadic __cdecl CExoString::Format(sFormat.CStr(), fValue).
 * 5. Pushes sResult.CStr() via StackPushString(const CExoString&) (implicit CExoString conversion). Returns -99 (0xFFFFFF9D, VM_ERROR_STACK_OVERFLOW) on failure, or 0 on success.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) allocates a 0x30-byte frame (three 4-byte locals + three 12-byte CExoStrings) under x86 SEH, tail-merges the two CExoString::Format format-string branches, and promotes fValue to 64-bit double on the stack via fld/fstp QWORD PTR [esp].
 */

class CExoString {
public:
    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    const char* CStr() const;
    void Format(const char* szFormat, ...);

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopFloat(float* pValue);
    int StackPushString(const CExoString& sValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandFloatToString(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandFloatToString(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fValue;
    if (!pVM->StackPopFloat(&fValue)) {
        return -100;
    }

    int nWidth;
    if (!pVM->StackPopInteger(&nWidth)) {
        return -100;
    }

    if (nWidth >= 18) {
        nWidth = 18;
    } else if (nWidth < 0) {
        nWidth = 0;
    }

    int nDecimals;
    if (!pVM->StackPopInteger(&nDecimals)) {
        return -100;
    }

    if (nDecimals >= 10) {
        nDecimals = 9;
    } else if (nDecimals < 0) {
        nDecimals = 0;
    }

    CExoString sFormat;
    if (nWidth >= 10) {
        sFormat.Format("%%%2d.%02df", nWidth, nDecimals);
    } else {
        sFormat.Format("%%%1d.%02df", nWidth, nDecimals);
    }

    CExoString sResult;
    sResult.Format(sFormat.CStr(), fValue);

    if (!pVM->StackPushString(sResult.CStr())) {
        return -99;
    }

    return 0;
}
