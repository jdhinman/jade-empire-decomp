// Function: je_game_0044e610
// Address:  0x0044e610 (390 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:51:19.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e610
/*
 * Notes:
 * CNWSDialog::RunConditionalScript(CNWSObject* pOwner, const CExoString& sScriptName, int bInvertResult, int nScriptParam) evaluates a conditional NWScript attached to a dialog entry or reply in Jade Empire's BioWare Aurora dialog system. It first caches the global CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine (0x0076c924 + 0x9c) and stores nScriptParam into CNWSDialog::m_nLastScriptParam (+0x78) so the script can query the dialog parameter. If sScriptName equals "" (0x006538e0), the condition succeeds immediately and returns 1.
 * 
 * Otherwise, it constructs a local 12-byte CExoString copy (sScriptCopy) and invokes CVirtualMachine::RunScript (0x00697840) with &sScriptCopy, pOwner->m_idSelf (+0x08), and bOidValid = 1. If RunScript returns 0 (execution error), it logs ("Problem running script " + sScriptName + "\n").CStr() via Win32 OutputDebugStringA and returns 0. If RunScript returns 1, it queries CVirtualMachine::GetRunScriptReturnValue (0x006948c0) into nType and pValue; only when retrieval succeeds and nType == 3 (NWScript integer type) does it convert pValue != 0 to a boolean result (inverting when bInvertResult != 0), otherwise forcing the result to 0.
 * 
 * Codegen note: MSVC 7.1 (/O2 /EHsc) shrink-wraps esi after the empty-string fast return, reuses the dead stack slots of sScriptName and nScriptParam for pValue and nType, and uses explicit CExoString("\n") + local oidOwner to select exact callee-saved coloring (esi=nResult, edi=pVM/temp, ebp=sScriptName) and stack temporary layout.
 */

#include <windows.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* pszText);
    CExoString(const CExoString& sOther);
    ~CExoString();

    int operator==(const char* pszOther) const;
    CExoString operator+(const CExoString& sOther) const;
    const char* CStr() const;
};

class CVirtualMachine {
public:
    int RunScript(CExoString* pScriptName, unsigned int oidOwner, int bOidValid);
    int GetRunScriptReturnValue(int* pType, void** ppValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

struct CNWSObject {
    unsigned char m_pad00[0x8];
    unsigned int m_idSelf;
};

class CNWSDialog {
public:
    unsigned char m_pad00[0x78];
    int m_nLastScriptParam;

    int RunConditionalScript(CNWSObject* pOwner, const CExoString& sScriptName, int bInvertResult, int nScriptParam);
};

int CNWSDialog::RunConditionalScript(CNWSObject* pOwner, const CExoString& sScriptName, int bInvertResult, int nScriptParam)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    m_nLastScriptParam = nScriptParam;

    if (sScriptName == "") {
        return 1;
    }

    CExoString sScriptCopy(sScriptName);
    unsigned int oidOwner = pOwner->m_idSelf;
    int nResult = pVM->RunScript(&sScriptCopy, oidOwner, 1);

    if (nResult == 0) {
        OutputDebugStringA((CExoString("Problem running script ") + sScriptName + CExoString("\n")).CStr());
    } else if (nResult == 1) {
        int nType;
        void* pValue;
        if (pVM->GetRunScriptReturnValue(&nType, &pValue) && nType == 3) {
            nResult = (pValue != 0);
            if (bInvertResult) {
                nResult = !nResult;
            }
        } else {
            nResult = 0;
        }
    }

    return nResult;
}
