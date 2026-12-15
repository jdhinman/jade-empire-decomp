// Function: je_crt_004a0ce0
// Address:  0x004a0ce0 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:20:32.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a0ce0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandFindTableIndex is an NWScript virtual machine command handler that pops a table row index and lookup key from the VM stack, resolves a resource name from 2DA table 30, loads the referenced lookup table, searches for the key, and pushes the matching index back onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - (nCommandId, nParameters): unused __thiscall VM command arguments (ret 0x8).
 * - g_pAppManager (+0x9c m_pVirtualMachine): StackPopInteger(int*), StackPushInteger(int).
 * - g_pResourceTableManager (+0x00 m_pTables): bounds-checked array (+0x04 m_nNumElements, +0x0c m_pElements) asserting at exobase.h:1835 (0x72b); entry 30 (+0x78) contains m_2da at +0x1c (vtable +0xc GetStringEntry).
 * - CScriptTableLookup (16 B): m_nNumElements (+0x00), m_nArraySize (+0x04), m_pElements (+0x08, freed via delete[] in inline dtor), m_bLoaded (+0x0c).
 * 
 * Algorithm & Return Codes:
 * 1. Pops nTableRow and nSearchValue via two separate StackPopInteger checks; returns -100 (0xffffff9c, VM stack underflow) on either failure.
 * 2. Reads column 1 of row nTableRow from 2DA table 30 into CExoString sResName, converts to CResRef resRef(sResName), calls lookup.Load(resRef, 1), and computes nResult = lookup.FindIndex(nSearchValue).
 * 3. Pushes nResult via StackPushInteger; returns -99 (0xffffff9d, VM stack overflow) on failure or 0 on success.
 * 
 * Codegen: Separate if (!StackPopInteger) returns keep the -100 epilogue inline; CResRef as a named local avoids shifting esp before Load; unsigned int[4] storage in CResRef matches the non-/GS 0x34-byte stack frame.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
};

struct CResRef {
    unsigned int m_resRef[4];

    CResRef(const CExoString& sName);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CTwoDimArray {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual int GetStringEntry(int nRow, int nColumn, CExoString* pOutString);
};

class CTwoDimArrayResource {
public:
    unsigned char m_pad00[0x1c];
    CTwoDimArray m_2da;
};

class CTwoDimArrayList {
public:
    unsigned char m_pad00[0x04];
    int m_nNumElements;
    int m_nArraySize;
    CTwoDimArrayResource** m_pElements;

    CTwoDimArrayResource* GetAt(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CResourceTableManager {
public:
    CTwoDimArrayList* m_pTables;
};

extern CResourceTableManager* g_pResourceTableManager;

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

struct CScriptTableLookup {
    int m_nNumElements;
    int m_nArraySize;
    int* m_pElements;
    int m_bLoaded;

    CScriptTableLookup() : m_nNumElements(0), m_nArraySize(0), m_pElements(0) {}
    ~CScriptTableLookup() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Load(const CResRef& resRef, int bFlag);
    int FindIndex(int nValue);
};

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandFindTableIndex(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandFindTableIndex(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nTableRow;
    int nSearchValue;
    if (!pVM->StackPopInteger(&nTableRow)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nSearchValue)) {
        return -100;
    }

    CExoString sResName;
    g_pResourceTableManager->m_pTables->GetAt(30)->m_2da.GetStringEntry(nTableRow, 1, &sResName);

    CScriptTableLookup lookup;
    CResRef resRef(sResName);
    lookup.Load(resRef, 1);

    int nResult = lookup.FindIndex(nSearchValue);
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
