// Function: je_res_00662f20
// Address:  0x00662f20 (404 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:51:32.577Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00662f20
/*
 * Notes:
 * CExoKeyTable::BuildNewTable (0x00662f20, 404 B) in exoresfile.cpp (Resource_Scripting.cpp) initializes a CExoKeyTable resource index from one of four backing storage types (directory, BIFF, ERF/RIM, or memory/override table) while enforcing the 1,024-table ID cap.
 * 
 * Parameters & Key Struct Offsets (CExoKeyTable):
 * - this (ECX -> ESI): CExoKeyTable* instance (+0x04 int m_bLoaded, +0x28 unsigned long m_nTableType, +0x2c CExoString m_sName, +0x44 unsigned long m_nTableId).
 * - nTableType (unsigned long, [esp+4]): 1=directory (0x00662760), 2=BIFF (0x00661d90), 3=ERF/RIM (0x00662010), 4=memory/override (0x00662640).
 * - sName (const CExoString&, [esp+8]): table path/identifier; empty string ("") causes immediate return 0.
 * - nTableId (unsigned long, [esp+0xc]): encoded table ID whose low 28 bits are checked against 0x400 (1024).
 * - nArg3 ([esp+0x10]), bLoadedFlag ([esp+0x14]), nArg5 ([esp+0x18]), nArg6 ([esp+0x1c]): builder options and memory-table arguments.
 * 
 * Algorithm & Side Effects:
 * - Rejects empty sName via CExoString::operator== (0x006538e0), then copies sName into m_sName (+0x2c, 0x00653700).
 * - If bLoadedFlag != 0 and m_bLoaded != 0, returns 1 without rebuilding.
 * - If m_bLoaded == 1 and nTableType == 4, delegates to RebuildMemoryTable(0) (0x00662450).
 * - Stores m_bLoaded = bLoadedFlag and dispatches via a 4-entry direct jump table (0x006630a4) on nTableType 1..4: case 1 clears m_nTableId = 0 and builds directory table; cases 2, 3, and 4 assert (nTableId & 0xfffffff) < 0x400 (exoresfile.cpp lines 0x6a9, 0x6b1, 0x6b9), store m_nTableId and m_nTableType, and call the corresponding builder. Unknown types return 0.
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing the 4-case switch directly on nTableType with inline m_nTableId/m_nTableType assignments reproduces the 4-entry jump table and all 115 instructions byte-for-byte on first attempt.
 * - Modders expanding mounted archive counts beyond 1,024 key tables must raise the 0x400 assertion threshold and widen the 28-bit table ID encoding.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CExoStringObj {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const char* szOther) const;
    CExoStringObj& operator=(const CExoStringObj& other);
};

class CExoKeyTable {
public:
    unsigned char m_pad00[0x4];
    int m_bLoaded;
    unsigned char m_pad08[0x20];
    unsigned long m_nTableType;
    CExoStringObj m_sName;
    unsigned char m_pad34[0x10];
    unsigned long m_nTableId;

    int RebuildMemoryTable(int nFlag);
    int BuildDirectoryTable(int nArg3);
    int BuildBiffTable(int nArg3);
    int BuildErfTable(int nArg3);
    int BuildMemoryTable(int nArg3, int nArg5, int nArg6);

    int BuildNewTable(unsigned long nTableType, const CExoStringObj& sName, unsigned long nTableId, int nArg3, int bLoadedFlag, int nArg5, int nArg6);
};

int CExoKeyTable::BuildNewTable(unsigned long nTableType, const CExoStringObj& sName, unsigned long nTableId, int nArg3, int bLoadedFlag, int nArg5, int nArg6) {
    if (sName == "") {
        return 0;
    }

    m_sName = sName;

    if (bLoadedFlag != 0 && m_bLoaded != 0) {
        return 1;
    }

    if (m_bLoaded == 1 && nTableType == 4) {
        return RebuildMemoryTable(0);
    }

    m_bLoaded = bLoadedFlag;

    switch (nTableType) {
    case 1:
        m_nTableId = 0;
        m_nTableType = 1;
        return BuildDirectoryTable(nArg3);
    case 2:
        if ((nTableId & 0xfffffff) >= 0x400) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x6a9, ".\\exoresfile.cpp", "CExoKeyTable::BuildNewTable:\nToo many Key tables");
        }
        m_nTableId = nTableId;
        m_nTableType = 2;
        return BuildBiffTable(nArg3);
    case 3:
        if ((nTableId & 0xfffffff) >= 0x400) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x6b1, ".\\exoresfile.cpp", "CExoKeyTable::BuildNewTable:\nToo many Key tables");
        }
        m_nTableId = nTableId;
        m_nTableType = 3;
        return BuildErfTable(nArg3);
    case 4:
        if ((nTableId & 0xfffffff) >= 0x400) {
            g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x6b9, ".\\exoresfile.cpp", "CExoKeyTable::BuildNewTable:\nToo many Key tables");
        }
        m_nTableId = nTableId;
        m_nTableType = 4;
        return BuildMemoryTable(nArg3, nArg5, nArg6);
    default:
        return 0;
    }
}
