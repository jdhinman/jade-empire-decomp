// Function: je_crt_00501eb0
// Address:  0x00501eb0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:55:39.150Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501eb0
/*
 * Notes:
 * CExoArrayListInt::GetElementAt39 (VA 0x00501eb0, 56 bytes) is a specialized bounds-checked element accessor for a BioWare Aurora dynamic array container (CExoArrayList<int> / CExoArrayList<void*>) retrieving fixed element index 39 (byte offset 0x9c = 39 * 4) from the backing element buffer.
 * 
 * Calling convention and layout: __thiscall with this in ECX and zero stack arguments. The container layout places allocated capacity at +0x00, active element count m_nCount at +0x04, growth increment at +0x08, and the contiguous 32-bit element pointer m_pElements at +0x0c. The global engine singleton g_pExoBase (0x0076c588) exposes its CExoDebug* instance at offset +0x08.
 * 
 * Algorithm and side effects:
 * 1. Compares m_nCount (+0x04) against 39 (0x27).
 * 2. If m_nCount <= 39, calls g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL) (VA 0x006531f0, line 0x72b).
 * 3. Loads m_pElements (+0x0c) and returns m_pElements[39] (offset +0x9c) in EAX.
 * 
 * Edge cases and codegen: Because CExoDebug::Assert returns normally after logging or reporting the bounds failure, the element dereference at m_pElements[39] executes on both paths. Under MSVC 7.1 /O2, the compiler tail-duplicates the epilogue and return load into both the post-assert fall-through path (using ECX) and the in-bounds jg branch target (using EDX).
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

    int GetElementAt39();
};

int CExoArrayListInt::GetElementAt39() {
    if (m_nCount <= 39) {
        g_pExoBase->m_pExoDebug->Assert(
            1835,
            "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
            0);
    }
    return m_pElements[39];
}
