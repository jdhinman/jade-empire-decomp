// Function: je_crt_004e9700
// Address:  0x004e9700 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:54:48.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9700
/*
 * Notes:
 * CExoArrayListInt::GetElementAt62 (VA 0x004e9700, 56 bytes) is a specialized bounds-checked element accessor for a BioWare Aurora dynamic array container (CExoArrayList<int> / CExoArrayList<void*>) fetching fixed element index 62 (byte offset 0xf8 = 62 * 4) from the backing element buffer.
 * 
 * Calling convention and layout: __thiscall with this in ECX and zero stack arguments. The container layout places the allocated capacity at +0x00, active element count m_nCount at +0x04, growth increment at +0x08, and the contiguous 32-bit element pointer m_pElements at +0x0c. The global engine singleton g_pExoBase (0x0076c588) holds the CExoDebug* pointer at offset +0x08.
 * 
 * Algorithm and side effects:
 * 1. Checks whether m_nCount (+0x04) is less than or equal to 62 (0x3e).
 * 2. When out of bounds, invokes g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL) (VA 0x006531f0, line 0x72b).
 * 3. Loads m_pElements (+0x0c) and returns m_pElements[62] (offset +0xf8) in EAX.
 * 
 * Edge cases and codegen: The assertion logs/reports the bounds violation without aborting execution, so the out-of-bounds read at m_pElements[62] still executes if the assertion returns. Under MSVC 7.1 /O2, the compiler tail-duplicates the return sequence (load m_pElements, read +0xf8, pop esi, ret) into both the fall-through post-assert path (using ECX) and the in-bounds jg target path (using EDX).
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;          // +0x08
};

extern CExoBase* g_pExoBase;

class CExoArrayListInt {
public:
    int m_nArraySize;                // +0x00
    int m_nCount;                    // +0x04
    int m_nGrowSize;                 // +0x08
    int* m_pElements;                // +0x0c

    int GetElementAt62();
};

int CExoArrayListInt::GetElementAt62() {
    if (m_nCount <= 62) {
        g_pExoBase->m_pExoDebug->Assert(
            1835,
            "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
            0);
    }
    return m_pElements[62];
}
