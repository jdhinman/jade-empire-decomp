// Function: je_res_00697e60
// Address:  0x00697e60 (3704 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:40:46.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697e60
/*
 * Notes:
 * Subsystem & Purpose: CVirtualMachineDebuggerInstance::LoadDebugInfo(CVirtualMachineDebugLoader*) (VA 0x00697e60, 3,704 bytes, 1,172 x86 instructions, Resource_Scripting.cpp) parses a BioWare NWScript debug info (.ndb) text resource loaded via CVirtualMachineDebugLoader into the debugger instance's symbol tables for source files, structs/fields, functions/parameters, local variables, and bytecode-to-line mappings. Called by CVirtualMachineDebuggerInstance::SpawnDebugger (je_res_0069bdf0).
 * 
 * ABI & Registers: 32-bit x86 __thiscall (this in ECX -> ESI, 1 stack arg CVirtualMachineDebugLoader* pDebugLoader at [esp+0x864] -> EBX, ret 0x4, return int 1 on success / 0 on parse failure in EAX). Local frame is 0x850 bytes with /GS 1.0 security cookie guarding two 1024-byte sscanf scratch buffers (szBuf1 at -0x810, szBuf2 at -0x410) and /EHsc SEH states 0..8 guarding CExoString array new[] constructions.
 * 
 * Struct Layouts & Callees: CVirtualMachineDebugLoader embeds CRes* m_pRes at +0x08 and int m_bLoaded at +0x1c; GetDataPtr() and GetSize() inline the m_bLoaded guard and call CRes::GetData (je_res_00664da0) and CRes::GetSize (je_crt_0065e600). CVirtualMachineDebuggerInstance stores counts and parallel heap arrays at +0x18..+0x78 (files +0x18/+0x1c; structs +0x20..+0x30; functions +0x34..+0x4c; variables +0x50..+0x64; lines +0x68..+0x78). CExoString is 12 bytes (je_crt_006b29db eh_vector_destructor_iterator, je_crt_006b2876 eh_vector_constructor_iterator, je_crt_006537b0 operator=(const char*)). Line advancement uses LoadDebugInfoLine (je_res_00697e10), called out-of-line once for the header and inlined by /Ob2 inside all 7 parsing loops.
 * 
 * Edge Cases & Invariants: Previously allocated tables are freed (with nested delete[] loops for struct fields and function parameter arrays) before reallocating when each section count > 0. Bytecode offsets subtract 13 bytes (the NCS header size), preserving -1 sentinel variable end addresses. Truncated buffers terminate loops cleanly via nPos < nSize; malformed sscanf lines return 0 immediately.
 * 
 * MSVC .NET 2003 Codegen Rationale: Storing the header sscanf return value in a named local (int nCount = sscanf(...); if (nCount != 5)) shifts c2.dll's symbol/live-range numbering so Chaitin-Briggs graph coloring assigns pData to EDI before pDebugLoader to EBX, allowing the prologue scheduler to hoist `mov ebx, [esp+0x864]` immediately after `push ebx` and achieving a 100.00% (1,172/1,172) exact match.
 */

extern "C" int sscanf(const char* buffer, const char* format, ...);

class CExoString {
public:
    int m_nData[3];

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* pszSource);
};

class CRes {
public:
    void* GetData();
    unsigned long GetSize();
};

class CVirtualMachineDebugLoader {
public:
    int m_pad00[2];
    CRes* m_pRes;
    int m_pad0c[4];
    int m_bLoaded;

    void* GetDataPtr() {
        if (!m_bLoaded) {
            return 0;
        }
        return m_pRes->GetData();
    }

    unsigned long GetSize() {
        if (!m_bLoaded) {
            return 0;
        }
        return m_pRes->GetSize();
    }
};

class CVirtualMachineDebuggerInstance {
public:
    int m_pad00[6];
    int m_nNumFiles;                   // +0x18
    CExoString* m_psFileNames;         // +0x1c
    int m_nNumStructs;                 // +0x20
    CExoString* m_psStructNames;       // +0x24
    int* m_pnStructFieldCounts;        // +0x28
    CExoString** m_ppsStructFieldNames;// +0x2c
    CExoString** m_ppsStructFieldTypes;// +0x30
    int m_nNumFunctions;               // +0x34
    CExoString* m_psFuncNames;         // +0x38
    int* m_pnFuncStartAddr;            // +0x3c
    int* m_pnFuncEndAddr;              // +0x40
    int* m_pnFuncParamCounts;          // +0x44
    CExoString* m_psFuncReturnTypes;   // +0x48
    CExoString** m_ppsFuncParamTypes;  // +0x4c
    int m_nNumVariables;               // +0x50
    int* m_pnVarStartAddr;             // +0x54
    int* m_pnVarEndAddr;               // +0x58
    int* m_pnVarStackLoc;              // +0x5c
    CExoString* m_psVarTypes;          // +0x60
    CExoString* m_psVarNames;          // +0x64
    int m_nNumLines;                   // +0x68
    int* m_pnLineFileIdx;              // +0x6c
    int* m_pnLineNum;                  // +0x70
    int* m_pnLineStartAddr;            // +0x74
    int* m_pnLineEndAddr;              // +0x78

    char* LoadDebugInfoLine(char* pData, unsigned long nSize, unsigned long nCurPos, unsigned long* pnNextPos);
    int LoadDebugInfo(CVirtualMachineDebugLoader* pDebugLoader);
};

char* CVirtualMachineDebuggerInstance::LoadDebugInfoLine(char* pData, unsigned long nSize, unsigned long nCurPos, unsigned long* pnNextPos) {
    char* p = pData + nCurPos;
    while (nCurPos < nSize && *p != '\n' && *p != '\r') {
        p++;
        nCurPos++;
    }
    while (nCurPos < nSize && (*p == '\n' || *p == '\r')) {
        p++;
        nCurPos++;
    }
    *pnNextPos = nCurPos;
    return p;
}

int CVirtualMachineDebuggerInstance::LoadDebugInfo(CVirtualMachineDebugLoader* pDebugLoader) {
    char* pData = (char*)pDebugLoader->GetDataPtr();
    unsigned long nSize = pDebugLoader->GetSize();
    unsigned long nPos = 0;

    int nFiles;
    int nStructs;
    int nFuncs;
    int nVars;
    int nLines;

    char szBuf1[1024];
    char szBuf2[1024];

    char* pLine = LoadDebugInfoLine(pData, nSize, 0, &nPos);
    int nCount = sscanf(pLine, "%d %d %d %d %d", &nFiles, &nStructs, &nFuncs, &nVars, &nLines);
    if (nCount != 5) {
        return 0;
    }

    if (m_psFileNames) {
        delete[] m_psFileNames;
    }
    if (nFiles > 0) {
        m_psFileNames = new CExoString[nFiles];
    } else {
        m_psFileNames = 0;
    }

    int nFile = 0;
    while (nPos < nSize && nFile < nFiles) {
        char c1;
        char c2;
        char c3;
        pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
        if (sscanf(pLine, "%c%c%c %s\n", &c1, &c2, &c3, szBuf1) != 4) {
            return 0;
        }
        m_psFileNames[nFile] = szBuf1;
        nFile++;
    }
    m_nNumFiles = nFiles;

    if (m_nNumStructs > 0) {
        if (m_psStructNames) {
            delete[] m_psStructNames;
        }
        if (m_pnStructFieldCounts) {
            delete[] m_pnStructFieldCounts;
        }
        if (m_ppsStructFieldNames) {
            for (int j = 0; j < m_nNumStructs; j++) {
                if (m_ppsStructFieldNames[j]) {
                    delete[] m_ppsStructFieldNames[j];
                    m_ppsStructFieldNames[j] = 0;
                }
            }
            delete[] m_ppsStructFieldNames;
        }
        if (m_ppsStructFieldTypes) {
            for (int j = 0; j < m_nNumStructs; j++) {
                if (m_ppsStructFieldTypes[j]) {
                    delete[] m_ppsStructFieldTypes[j];
                    m_ppsStructFieldTypes[j] = 0;
                }
            }
            delete[] m_ppsStructFieldTypes;
        }
        m_nNumStructs = 0;
    }

    if (nStructs > 0) {
        m_psStructNames = new CExoString[nStructs];
        m_pnStructFieldCounts = new int[nStructs];
        m_ppsStructFieldNames = new CExoString*[nStructs];
        m_ppsStructFieldTypes = new CExoString*[nStructs];
    } else {
        m_psStructNames = 0;
        m_pnStructFieldCounts = 0;
        m_ppsStructFieldNames = 0;
        m_ppsStructFieldTypes = 0;
    }

    int nStruct = 0;
    while (nPos < nSize && nStruct < nStructs) {
        char c1;
        int nFields;
        pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
        if (sscanf(pLine, "%c %d %s\n", &c1, &nFields, szBuf1) != 3) {
            return 0;
        }
        m_psStructNames[nStruct] = szBuf1;
        m_pnStructFieldCounts[nStruct] = nFields;
        m_ppsStructFieldNames[nStruct] = 0;
        m_ppsStructFieldTypes[nStruct] = 0;
        if (nFields != 0) {
            m_ppsStructFieldNames[nStruct] = new CExoString[nFields];
            m_ppsStructFieldTypes[nStruct] = new CExoString[nFields];
        }
        int j = 0;
        while (nPos < nSize && j < nFields) {
            char fc1;
            char fc2;
            pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
            if (sscanf(pLine, "%c%c %s %s\n", &fc1, &fc2, szBuf1, szBuf2) != 4) {
                return 0;
            }
            m_ppsStructFieldTypes[nStruct][j] = szBuf1;
            m_ppsStructFieldNames[nStruct][j] = szBuf2;
            j++;
        }
        nStruct++;
    }
    m_nNumStructs = nStructs;

    if (m_nNumFunctions > 0) {
        if (m_psFuncNames) {
            delete[] m_psFuncNames;
        }
        if (m_pnFuncStartAddr) {
            delete[] m_pnFuncStartAddr;
        }
        if (m_pnFuncEndAddr) {
            delete[] m_pnFuncEndAddr;
        }
        if (m_psFuncReturnTypes) {
            delete[] m_psFuncReturnTypes;
        }
        if (m_pnFuncParamCounts) {
            delete[] m_pnFuncParamCounts;
        }
        if (m_ppsFuncParamTypes) {
            for (int j = 0; j < m_nNumFunctions; j++) {
                if (m_ppsFuncParamTypes[j]) {
                    delete[] m_ppsFuncParamTypes[j];
                    m_ppsFuncParamTypes[j] = 0;
                }
            }
            delete[] m_ppsFuncParamTypes;
        }
        m_nNumFunctions = 0;
    }

    if (nFuncs > 0) {
        m_psFuncNames = new CExoString[nFuncs];
        m_pnFuncStartAddr = new int[nFuncs];
        m_pnFuncEndAddr = new int[nFuncs];
        m_psFuncReturnTypes = new CExoString[nFuncs];
        m_pnFuncParamCounts = new int[nFuncs];
        m_ppsFuncParamTypes = new CExoString*[nFuncs];
    } else {
        m_psFuncNames = 0;
        m_pnFuncStartAddr = 0;
        m_pnFuncEndAddr = 0;
        m_psFuncReturnTypes = 0;
        m_pnFuncParamCounts = 0;
        m_ppsFuncParamTypes = 0;
    }

    int nFunc = 0;
    while (nPos < nSize && nFunc < nFuncs) {
        char c1;
        int nStart;
        int nEnd;
        int nParams;
        pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
        if (sscanf(pLine, "%c %x %x %d %s %s\n", &c1, &nStart, &nEnd, &nParams, szBuf1, szBuf2) != 6) {
            return 0;
        }
        m_psFuncNames[nFunc] = szBuf2;
        m_pnFuncStartAddr[nFunc] = nStart - 13;
        m_pnFuncEndAddr[nFunc] = nEnd - 13;
        m_pnFuncParamCounts[nFunc] = nParams;
        m_psFuncReturnTypes[nFunc] = szBuf1;
        m_ppsFuncParamTypes[nFunc] = 0;
        if (nParams != 0) {
            m_ppsFuncParamTypes[nFunc] = new CExoString[nParams];
        }
        int j = 0;
        while (nPos < nSize && j < nParams) {
            char pc1;
            char pc2;
            pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
            if (sscanf(pLine, "%c%c %s\n", &pc1, &pc2, szBuf1) != 3) {
                return 0;
            }
            m_ppsFuncParamTypes[nFunc][j] = szBuf1;
            j++;
        }
        nFunc++;
    }
    m_nNumFunctions = nFuncs;

    if (m_pnVarStartAddr) {
        delete[] m_pnVarStartAddr;
    }
    if (m_pnVarEndAddr) {
        delete[] m_pnVarEndAddr;
    }
    if (m_pnVarStackLoc) {
        delete[] m_pnVarStackLoc;
    }
    if (m_psVarTypes) {
        delete[] m_psVarTypes;
    }
    if (m_psVarNames) {
        delete[] m_psVarNames;
    }

    if (nVars > 0) {
        m_pnVarStartAddr = new int[nVars];
        m_pnVarEndAddr = new int[nVars];
        m_pnVarStackLoc = new int[nVars];
        m_psVarTypes = new CExoString[nVars];
        m_psVarNames = new CExoString[nVars];
    } else {
        m_pnVarStartAddr = 0;
        m_pnVarEndAddr = 0;
        m_pnVarStackLoc = 0;
        m_psVarTypes = 0;
        m_psVarNames = 0;
    }

    int nVar = 0;
    while (nPos < nSize && nVar < nVars) {
        char c1;
        int nStart;
        int nEnd;
        int nStackLoc;
        pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
        if (sscanf(pLine, "%c %x %x %x %s %s\n", &c1, &nStart, &nEnd, &nStackLoc, szBuf1, szBuf2) != 6) {
            return 0;
        }
        m_pnVarStartAddr[nVar] = nStart - 13;
        if (nEnd == -1) {
            m_pnVarEndAddr[nVar] = -1;
        } else {
            m_pnVarEndAddr[nVar] = nEnd - 13;
        }
        m_pnVarStackLoc[nVar] = nStackLoc;
        m_psVarTypes[nVar] = szBuf1;
        m_psVarNames[nVar] = szBuf2;
        nVar++;
    }
    m_nNumVariables = nVars;

    if (m_pnLineFileIdx) {
        delete[] m_pnLineFileIdx;
        m_pnLineFileIdx = 0;
    }
    if (m_pnLineNum) {
        delete[] m_pnLineNum;
        m_pnLineNum = 0;
    }
    if (m_pnLineStartAddr) {
        delete[] m_pnLineStartAddr;
        m_pnLineStartAddr = 0;
    }
    if (m_pnLineEndAddr) {
        delete[] m_pnLineEndAddr;
        m_pnLineEndAddr = 0;
    }

    if (nLines > 0) {
        m_pnLineFileIdx = new int[nLines];
        m_pnLineNum = new int[nLines];
        m_pnLineStartAddr = new int[nLines];
        m_pnLineEndAddr = new int[nLines];
    }

    int nLine = 0;
    while (nPos < nSize && nLine < nLines) {
        char c1;
        int nFileIdx;
        int nLineNum;
        int nStart;
        int nEnd;
        pLine = LoadDebugInfoLine(pData, nSize, nPos, &nPos);
        if (sscanf(pLine, "%c%02d %d %x %x", &c1, &nFileIdx, &nLineNum, &nStart, &nEnd) != 5) {
            return 0;
        }
        m_pnLineFileIdx[nLine] = nFileIdx;
        m_pnLineNum[nLine] = nLineNum;
        m_pnLineStartAddr[nLine] = nStart - 13;
        m_pnLineEndAddr[nLine] = nEnd - 13;
        nLine++;
    }
    m_nNumLines = nLines;

    return 1;
}
