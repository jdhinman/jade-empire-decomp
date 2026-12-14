// Function: je_res_0064d5d0
// Address:  0x0064d5d0 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:12:45.274Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d5d0
/*
 * Notes:
 * Subsystem & Role:
 * CResHandleArray::~CResHandleArray() is the destructor for a dynamically allocated array container of 4-byte resource handle entries in Resource_Scripting.cpp. It invokes each element's non-trivial destructor via the MSVC vector-destructor helper and releases the cookie-prefixed heap block via operator delete[].
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall destructor (this pointer in ECX, 0 stack arguments, void return, plain ret).
 * - CResHandleArray layout:
 *   - +0x00: CResHandleEntry* m_pElements (nullable pointer to a heap array allocated with operator new[], preceded by a 4-byte element-count cookie at m_pElements - 4).
 * - CResHandleEntry layout:
 *   - sizeof(CResHandleEntry) == 4 bytes (void* m_pHandle), with an out-of-line non-trivial destructor ~CResHandleEntry() at 0x005b1c40.
 * 
 * Algorithm & Side Effects:
 * Checks whether m_pElements is non-null; if null, returns immediately. Otherwise reads the array length cookie at [m_pElements - 4], calls __ehvec_dtor(m_pElements, 4, count, ~CResHandleEntry) to destroy each element in reverse order, and frees the original allocation base (m_pElements - 4) with operator delete[].
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) generates the null-check directly from delete[] m_pElements (mov eax, [ecx]; test eax, eax; je ret), saves ESI only on the non-null path to preserve the cookie-adjusted base pointer (lea esi, [eax-4]) across __ehvec_dtor, and cleans the 4-byte operator delete[] argument with add esp, 4 before popping ESI.
 */

class CResHandleEntry {
public:
    ~CResHandleEntry();
    void* m_pHandle;
};

class CResHandleArray {
public:
    ~CResHandleArray();
    CResHandleEntry* m_pElements;
};

CResHandleArray::~CResHandleArray() {
    delete[] m_pElements;
}
