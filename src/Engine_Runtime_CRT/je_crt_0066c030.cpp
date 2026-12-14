// Function: je_crt_0066c030
// Address:  0x0066c030 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:14:00.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066c030
/*
 * Notes:
 * CExoUniqueArray::Remove (VA 0x0066c030, Engine_Runtime_CRT.cpp) is a __thiscall (1 stack arg, ret 0x4) unique-element removal method from ..\commoninclude\exobase.h that locates a 32-bit element in a dynamic array, asserts if not found, deletes it by index, and verifies no duplicate instances remain.
 * 
 * Struct Layout (CExoUniqueArray):
 * - +0x00: int m_nCount (active element count).
 * - +0x04: int m_nCapacity.
 * - +0x08: unsigned int* m_pElements (backing array of 32-bit values/pointers).
 * 
 * Parameters:
 * - item (esp+0x4): const unsigned int& reference to the value to remove.
 * 
 * Algorithm & Side Effects:
 * 1. Linearly scans m_pElements[0..m_nCount-1] for item.
 * 2. If i >= m_nCount (not found), triggers g_pExoBase->m_pDebug->Assert(0x80d, "..\\commoninclude\\exobase.h", NULL) (VA 0x006531f0, global 0x0076c588).
 * 3. Calls DelIndex(i) (VA 0x0066a840) to erase the element.
 * 4. Re-scans m_pElements[0..m_nCount-1] and asserts at line 0x811 if any duplicate copy of item still exists.
 * 
 * Codegen Notes:
 * Matches 48/48 instructions (stack_delta=0) on the first pass under MSVC 7.1 (/O2 /G7), including pointer-incrementing scan in the first loop and indexed [ecx+esi*4] scan in the post-removal verification loop.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoUniqueArray {
public:
    int m_nCount;
    int m_nCapacity;
    unsigned int* m_pElements;

    void DelIndex(int nIndex);
    void Remove(const unsigned int& item);
};

void CExoUniqueArray::Remove(const unsigned int& item) {
    int i;
    for (i = 0; i < m_nCount; ++i) {
        if (m_pElements[i] == item) {
            break;
        }
    }
    if (i >= m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x80d, "..\\commoninclude\\exobase.h", 0);
    }
    DelIndex(i);
    for (int j = 0; j < m_nCount; ++j) {
        if (m_pElements[j] == item) {
            g_pExoBase->m_pDebug->Assert(0x811, "..\\commoninclude\\exobase.h", 0);
        }
    }
}
