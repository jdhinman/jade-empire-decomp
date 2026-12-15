// Function: je_res_00697470
// Address:  0x00697470 (431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:34:26.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697470
/*
 * Notes:
 * CVirtualMachine::SaveScriptSituation serializes a deferred NWScript execution state (CVirtualMachineScript, used by DelayCommand/AssignCommand) into a GFF struct for savegames.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachine*): m_nRecursionLevel (+0x0C), m_pVirtualMachineScript[8] (+0x10, stride 0x28).
 * - pScript (CVirtualMachineScript*): m_pStack (+0x00), m_nStackSize (+0x04), m_nInstructPtr (+0x08), m_nSecondaryInstructPtr (+0x0C), m_pCode (+0x10), m_nCodeSize (+0x14), m_sScriptName (+0x18, 12-byte CExoString).
 * - pRes (CResGFF*), pStruct (CResStruct*): target GFF writer and parent struct.
 * 
 * Algorithm:
 * 1. If pScript has resident bytecode (m_pCode && m_nCodeSize), writes "CodeSize" (INT) and "Code" (VOID).
 * 2. Otherwise loads the script by m_sScriptName via SetUpParsingScripts. On success (0), writes "CodeSize" and "Code" from m_pVirtualMachineScript[m_nRecursionLevel], calls DeleteScript, and decrements m_nRecursionLevel. On failure, asserts via CExoDebug::Assert (scriptvmcore.cpp:0xDE6).
 * 3. Conditionally writes non-zero "InstructionPtr", "SecondaryPtr", non-empty "Name", and non-zero "StackSize".
 * 4. Adds child "Stack" struct (type 0), calls CVirtualMachineStack::SaveStack, and returns 1.
 * 
 * Codegen:
 * SEH frame protects the scoped empty CExoString(""). Caching m_nCodeSize and m_pCode in locals before the branch reproduces the exact load schedule.
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szString);
    ~CExoString();
    int operator==(const CExoString& other) const;
};

struct CResStruct
{
    int m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

class CResGFF
{
public:
    int AddStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szLabel, unsigned long nType);
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel);
    int WriteFieldCExoString(CResStruct* pStruct, const CExoString& sValue, const char* szLabel);
    int WriteFieldVOID(CResStruct* pStruct, const void* pData, unsigned long nSize, const char* szLabel);
};

class CExoDebug
{
public:
    void Assert(int nLineNumber, const char* szFileName, const char* szMessage);
};

struct CExoBase
{
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CVirtualMachineStack
{
public:
    int SaveStack(CResGFF* pRes, CResStruct* pStruct);
};

struct CVirtualMachineScript
{
    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructPtr;
    int m_nSecondaryInstructPtr;
    char* m_pCode;
    int m_nCodeSize;
    CExoString m_sScriptName;
    int m_nLoadedFromSave;
};

class CVirtualMachine
{
public:
    unsigned char m_pad00[0x0c];
    int m_nRecursionLevel;
    CVirtualMachineScript m_pVirtualMachineScript[8];

    int SetUpParsingScripts(CExoString* pScriptName);
    void DeleteScript(CVirtualMachineScript* pScript);
    int SaveScriptSituation(CVirtualMachineScript* pScript, CResGFF* pRes, CResStruct* pStruct);
};

int CVirtualMachine::SaveScriptSituation(CVirtualMachineScript* pScript, CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct stackStruct;

    if (pScript->m_pCode != 0 && pScript->m_nCodeSize != 0)
    {
        pRes->WriteFieldINT(pStruct, pScript->m_nCodeSize, "CodeSize");
        pRes->WriteFieldVOID(pStruct, pScript->m_pCode, pScript->m_nCodeSize, "Code");
    }
    else
    {
        if (SetUpParsingScripts(&pScript->m_sScriptName) == 0)
        {
            if (m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize != 0)
            {
                pRes->WriteFieldINT(pStruct, m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize, "CodeSize");
            }
            int nCodeSize = m_pVirtualMachineScript[m_nRecursionLevel].m_nCodeSize;
            char* pCode = m_pVirtualMachineScript[m_nRecursionLevel].m_pCode;
            if (nCodeSize != 0 && pCode != 0)
            {
                pRes->WriteFieldVOID(pStruct, pCode, nCodeSize, "Code");
            }
            DeleteScript(&m_pVirtualMachineScript[m_nRecursionLevel]);
            m_nRecursionLevel--;
        }
        else
        {
            g_pExoBase->m_pExoDebug->Assert(
                0xde6,
                ".\\scriptvmcore.cpp",
                "Failed to save script.  Please tell MarkB if you see this.");
        }
    }

    if (pScript->m_nInstructPtr != 0)
    {
        pRes->WriteFieldINT(pStruct, pScript->m_nInstructPtr, "InstructionPtr");
    }
    if (pScript->m_nSecondaryInstructPtr != 0)
    {
        pRes->WriteFieldINT(pStruct, pScript->m_nSecondaryInstructPtr, "SecondaryPtr");
    }
    {
        CExoString sEmpty("");
        if (!(pScript->m_sScriptName == sEmpty))
        {
            pRes->WriteFieldCExoString(pStruct, pScript->m_sScriptName, "Name");
        }
    }
    if (pScript->m_nStackSize != 0)
    {
        pRes->WriteFieldINT(pStruct, pScript->m_nStackSize, "StackSize");
    }

    pRes->AddStruct(&stackStruct, pStruct, "Stack", 0);
    pScript->m_pStack->SaveStack(pRes, &stackStruct);
    return 1;
}
