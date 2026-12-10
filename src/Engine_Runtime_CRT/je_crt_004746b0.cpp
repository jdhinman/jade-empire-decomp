// Function: je_crt_004746b0
// Address:  0x004746b0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:05:54.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004746b0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora Engine container template library (`CExoArrayList<T*>::DeleteAllAndFree` in `Engine_Runtime_CRT.cpp`). Iterates backward through an array of heap-allocated polymorphic object pointers, removes and deletes each element via its virtual scalar deleting destructor, and releases the backing pointer array.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CExoArrayList<CManagedElement*>*` in `ecx` (preserved in `edi`), takes no arguments (`ret`).
 * - `+0x00` (`m_nNum`, `int`): current number of valid elements in the array.
 * - `+0x04` (`m_nArraySize`, `int`): allocated capacity of `m_pElements`.
 * - `+0x08` (`m_pElements`, `CManagedElement**`): heap buffer storing element pointers.
 * - `g_pExoBase` (`0x76c588`): global base singleton holding `m_pDebug` at `+0x08`, invoked on bounds failure at `../commoninclude\exobase.h` line `1835` (`0x72b`) via `0x6531f0`.
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `m_nNum - 1` down to `0`. On each iteration:
 *    - Bounds-checks `i` via `operator[]` (`0 <= i < m_nNum`, asserting otherwise) and loads `pElem = m_pElements[i]`.
 *    - Removes slot `i` via `DelIndex(i)` (`0x57ebe0`).
 *    - If `pElem != 0`, invokes `delete pElem` (virtual slot `+0x00` scalar deleting destructor with flag `1`).
 * 2. If `m_pElements != 0`, frees the backing array via `operator delete[]` (`0x6b2306`), resets `m_pElements = 0` and `m_nArraySize = 0`.
 * 3. Resets `m_nNum = 0`.
 * 
 * Modding & Codegen Notes:
 * Reverse iteration ensures `DelIndex(i)` removes from the tail in O(1) without shifting remaining elements. MSVC 7.1 shrink-wraps `push ebx` inside the `m_nNum - 1 >= 0` guard so empty arrays skip saving `ebx`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CManagedElement {
public:
    virtual ~CManagedElement();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void DelIndex(int nIndex);
    void DeleteAllAndFree();
};

template <>
void CExoArrayList<CManagedElement*>::DeleteAllAndFree() {
    for (int i = m_nNum - 1; i >= 0; --i) {
        CManagedElement* pElem = (*this)[i];
        DelIndex(i);
        if (pElem) {
            delete pElem;
        }
    }
    if (m_pElements) {
        delete[] m_pElements;
        m_pElements = 0;
        m_nArraySize = 0;
    }
    m_nNum = 0;
}
