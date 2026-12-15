// Function: je_crt_004edca0
// Address:  0x004edca0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:57:37.818Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004edca0
/*
 * Notes:
 * Subsystem & Role: Bounds-checked current-element accessor CExoListOwner::GetCurrentEntry in Engine_Runtime_CRT.cpp (VA 0x004edca0, 71 bytes, __thiscall). Returns the active 32-bit element from an embedded CExoArrayList<void*> using the object's stored current-index field, validating the index with the standard BioWare ExoBase assertion macro.
 * 
 * Layout & Key Offsets: The owning class contains a CExoArrayList<void*> at offset +0x464 (num at +0x464, array_size at +0x468, element pointer at +0x46C) and an int32_t m_nCurrentIndex at offset +0x584. On bounds failure, it dereferences the global CExoBase singleton (VA 0x0076c588) to obtain m_pExoDebug at offset +0x8.
 * 
 * Algorithm & Edge Cases: Loads m_nCurrentIndex into edi and checks if it is negative or >= m_aEntries.num. If out of range, it invokes CExoDebug::Assert (VA 0x006531f0) with line 1835 (0x72b), file path "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", and a NULL message pointer, then proceeds to index m_aEntries.element[m_nCurrentIndex] and return the pointer in eax.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) inlines CExoArrayList::operator[] completely and tail-duplicates the 5-instruction element fetch and epilogue (mov reg,[esi+0x46c] / mov eax,[reg+edi*4] / pop edi / pop esi / ret) for both the assertion-fallthrough path (using ecx) and the fast in-bounds path (using edx).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t num;
    int32_t array_size;
    T* element;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= num) {
            g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return element[nIndex];
    }
};

class CExoListOwner {
public:
    uint8_t m_pad00[0x464];
    CExoArrayList<void*> m_aEntries;
    uint8_t m_pad470[0x114];
    int32_t m_nCurrentIndex;

    void* GetCurrentEntry();
};

void* CExoListOwner::GetCurrentEntry() {
    return m_aEntries[m_nCurrentIndex];
}
