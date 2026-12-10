// Function: je_crt_004e4c10
// Address:  0x004e4c10 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:02:53.444Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4c10
/*
 * Notes:
 * CQuadArrayList::Add appends a 16-byte SQuadEntry element to the dynamic array list, doubling capacity (or starting at 16 entries) when full.
 * 
 * Parameters: const SQuadEntry& entry (4-byte pointer to 16-byte POD struct on stack, ret 4).
 * 
 * Key globals and fields: CQuadArrayList stores num (+0x0, active element count), array_size (+0x4, allocated capacity), and element (+0x8, contiguous array of 16-byte SQuadEntry structs). On invariant violation it reports through g_pExoBase->m_pDebug->Assert (+0x8).
 * 
 * Algorithm: Asserts num <= array_size (exobase.h line 1916). If num == array_size, grows storage by calling Allocate(array_size ? array_size * 2 : 16). Increments num and copies all four 32-bit words of entry into element[oldNum] using shl eax, 4 indexing.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) lowers num++ to add ecx, 1 and expands the 16-byte struct assignment into four inline mov dword instructions without calling memcpy.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SQuadEntry {
    int m_nField0;
    int m_nField1;
    int m_nField2;
    int m_nField3;

    SQuadEntry& operator=(const SQuadEntry& o) {
        m_nField0 = o.m_nField0;
        m_nField1 = o.m_nField1;
        m_nField2 = o.m_nField2;
        m_nField3 = o.m_nField3;
        return *this;
    }
};

class CQuadArrayList {
public:
    int num;
    int array_size;
    SQuadEntry* element;

    void Allocate(int nNewSize);
    void Add(const SQuadEntry& entry);
};

void CQuadArrayList::Add(const SQuadEntry& entry) {
    if (num > array_size) {
        g_pExoBase->m_pDebug->Assert(1916, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (num == array_size) {
        Allocate(array_size ? array_size * 2 : 16);
    }
    element[num++] = entry;
}
