// Function: je_crt_00694d20
// Address:  0x00694d20 (455 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:54:18.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694d20
/*
 * Notes:
 * CVirtualMachine::LoadScriptSituation deserializes a saved NWScript execution state (CVirtualMachineScript, twin of SaveScriptSituation at 0x00697470) from a GFF structure when loading a savegame.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachine*): bound to the newly created CVirtualMachineStack::m_pVM (+0x14).
 * - ppScript (CVirtualMachineScript**): output pointer receiving the newly allocated 0x28-byte CVirtualMachineScript (m_pStack +0x00, m_nStackSize +0x04, m_nInstructPtr +0x08, m_nSecondaryInstructPtr +0x0C, m_pCode +0x10, m_nCodeSize +0x14, m_sScriptName +0x18, m_nLoadedFromSave +0x24).
 * - pRes (CResGFF*), pStruct (CResStruct*): GFF reader and source struct.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates and constructs *ppScript via new CVirtualMachineScript() (ctor 0x00693EE0 under SEH state 0).
 * 2. Reads "CodeSize" (INT, default 0); if non-zero, allocates char[m_nCodeSize] for m_pCode, otherwise sets m_pCode = NULL.
 * 3. Reads "Code" (VOID) into m_pCode via ReadFieldVOID (0x00652300) and sets m_nLoadedFromSave = 1.
 * 4. Reads "InstructionPtr" (INT), "SecondaryPtr" (INT), "Name" (CExoString, default ""), and "StackSize" (INT).
 * 5. Looks up child struct "Stack" via GetStruct (0x00651960), allocates a 0x18-byte CVirtualMachineStack (zero-initializing +0x00..+0x10), sets m_pVM = this, restores the stack via CVirtualMachineStack::LoadStack (0x00694460), and returns 1.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) uses three SEH states (new CVirtualMachineScript, scoped local sEmpty, and ReadFieldCExoString return temporary) inside the 0x28-byte local frame.
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szString);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CResStruct
{
    int m_nStructIndex;

    CResStruct() : m_nStructIndex(-1) {}
};

class CResGFF
{
public:
    int GetStruct(CResStruct* pNewStruct, CResStruct* pParentStruct, const char* szLabel);
    int ReadFieldINT(CResStruct* pStruct, const char* szLabel, int& bSuccess, int nDefault);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int& bSuccess, const CExoString& sDefault);
    void* ReadFieldVOID(CResStruct* pStruct, void* pData, unsigned long nSize, const char* szLabel, int& bSuccess, void* pDefault);
};

class CVirtualMachine;

class CVirtualMachineStack
{
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    int m_pStackTypes;
    int m_pStackValues;
    CVirtualMachine* m_pVM;

    CVirtualMachineStack()
        : m_nStackPointer(0)
        , m_nBasePointer(0)
        , m_nTotalSize(0)
        , m_pStackTypes(0)
        , m_pStackValues(0)
    {
    }

    int LoadStack(CResGFF* pRes, CResStruct* pStruct);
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

    CVirtualMachineScript();
};

class CVirtualMachine
{
public:
    int LoadScriptSituation(CVirtualMachineScript** ppScript, CResGFF* pRes, CResStruct* pStruct);
};

int CVirtualMachine::LoadScriptSituation(CVirtualMachineScript** ppScript, CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;
    CResStruct cStackStruct;

    *ppScript = new CVirtualMachineScript();

    (*ppScript)->m_nCodeSize = pRes->ReadFieldINT(pStruct, "CodeSize", bSuccess, 0);
    if ((*ppScript)->m_nCodeSize != 0)
    {
        (*ppScript)->m_pCode = new char[(*ppScript)->m_nCodeSize];
    }
    else
    {
        (*ppScript)->m_pCode = 0;
    }

    pRes->ReadFieldVOID(pStruct, (*ppScript)->m_pCode, (*ppScript)->m_nCodeSize, "Code", bSuccess, 0);
    (*ppScript)->m_nLoadedFromSave = 1;
    (*ppScript)->m_nInstructPtr = pRes->ReadFieldINT(pStruct, "InstructionPtr", bSuccess, 0);
    (*ppScript)->m_nSecondaryInstructPtr = pRes->ReadFieldINT(pStruct, "SecondaryPtr", bSuccess, 0);
    {
        CExoString sEmpty("");
        (*ppScript)->m_sScriptName = pRes->ReadFieldCExoString(pStruct, "Name", bSuccess, sEmpty);
    }
    (*ppScript)->m_nStackSize = pRes->ReadFieldINT(pStruct, "StackSize", bSuccess, 0);

    pRes->GetStruct(&cStackStruct, pStruct, "Stack");
    (*ppScript)->m_pStack = new CVirtualMachineStack();
    (*ppScript)->m_pStack->m_pVM = this;
    (*ppScript)->m_pStack->LoadStack(pRes, &cStackStruct);

    return 1;
}
