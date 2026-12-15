// Function: je_crt_004725c0
// Address:  0x004725c0 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:06:44.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004725c0
/*
 * Notes:
 * Implements CScriptVariableTable::~CScriptVariableTable() in Engine_Runtime_CRT.cpp, destroying heap-allocated string and object entries stored inside a BioWare CExoArrayList of 12-byte CScriptVariable records.
 * 
 * Class Layout & Key Offsets:
 * - CExoArrayList<CScriptVariable> m_aVariables at +0x0 uses the { int num (+0x0), int array_size (+0x4), CScriptVariable* element (+0x8) } layout, with bounds-checked operator[] asserting via g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0).
 * - Each CScriptVariable record is 12 bytes (0xc) with short m_nType at +0x6 and void* m_pValue at +0x8.
 * 
 * Algorithm & Side Effects:
 * - Enters C++ EH state 0 and loops i from 0 while i < m_aVariables.num.
 * - For each entry with m_nType == 3, deletes m_pValue as a CExoString* (invoking ~CExoString and operator delete).
 * - For each entry with m_nType == 5, deletes m_pValue as a CScriptObjectValue* (invoking its non-virtual destructor and operator delete).
 * - Transitions to EH state -1 and runs ~CExoArrayList(), conditionally freeing m_aVariables.element via operator delete[].
 * 
 * Codegen Notes:
 * - MSVC 7.1 strength-reduces the 12-byte element stride into edi while keeping the index in ebp, shrink-wrapping push/pop ebx around the loop body and matching all 102 instructions with 0 stack delta.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    ~CExoString();
};

class CScriptObjectValue {
public:
    ~CScriptObjectValue();
};

template <class T>
struct CExoArrayList {
    int num;
    int array_size;
    T* element;

    ~CExoArrayList() {
        if (element != 0) {
            delete[] element;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= num) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return element[nIndex];
    }
};

struct CScriptVariable {
    unsigned char m_pad00[0x06];
    short m_nType;
    void* m_pValue;
};

class CScriptVariableTable {
public:
    CExoArrayList<CScriptVariable> m_aVariables;

    ~CScriptVariableTable();
};

CScriptVariableTable::~CScriptVariableTable() {
    for (int i = 0; i < m_aVariables.num; i++) {
        if (m_aVariables[i].m_nType == 3) {
            delete (CExoString*)m_aVariables[i].m_pValue;
        }
        if (m_aVariables[i].m_nType == 5) {
            delete (CScriptObjectValue*)m_aVariables[i].m_pValue;
        }
    }
}
