// Function: je_res_00663e20
// Address:  0x00663e20 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:58:32.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663e20
/*
 * Notes:
 * Reallocation method CExoArrayList<CExoArrayList<uint32_t>>::Allocate(int nSize) in Resource_Scripting.cpp, resizing a 2D Aurora array list of 32-bit values.
 * 
 * Signature: __thiscall void CExoArrayList<CExoArrayList<uint32_t>>::Allocate(int nSize).
 * 
 * Layout:
 * - +0x00: element (CExoArrayList<uint32_t>*, 12-byte elements).
 * - +0x04: num (active element count).
 * - +0x08: array_size (allocated capacity).
 * Each inner CExoArrayList<uint32_t> shares the same 12-byte layout (element, num, array_size), default constructor (0x00614a30), destructor (0x005a1a50), and Allocate(int) (0x0059a2d0).
 * 
 * Algorithm:
 * 1. Saves the old buffer pointer and computes nElementsToCopy = min(nSize, num).
 * 2. If nSize != 0, allocates new CExoArrayList<uint32_t>[nSize] (ehvec_ctor_iterator 0x006b2876 with SEH state 0). On allocation failure, restores the old element pointer and returns early without modifying array_size or freeing pOld. If nSize == 0, clears element and array_size to 0.
 * 3. Copies nElementsToCopy inner lists via inlined operator=, which caches other.num, resets dst.num to 0, calls inner Allocate(nNum), sets dst.num = nNum, and copies the 32-bit words.
 * 4. Destroys and frees pOld via delete[] (ehvec_dtor 0x006b2816 + operator delete 0x006b423a).
 * 
 * Codegen: Caching other.num in a local before inner Allocate keeps the count in edi across the call, matching the 0x0c-byte frame and `this` spill at [esp+0x10].
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList();
    ~CExoArrayList();

    void Allocate(int nSize);

    CExoArrayList<T>& operator=(const CExoArrayList<T>& other) {
        int nNum = other.num;
        num = 0;
        Allocate(nNum);
        num = nNum;
        for (int i = 0; i < nNum; ++i) {
            element[i] = other.element[i];
        }
        return *this;
    }
};

template <>
void CExoArrayList<CExoArrayList<uint32_t> >::Allocate(int nSize) {
    CExoArrayList<uint32_t>* pOld = element;
    int nElementsToCopy = (nSize < num) ? nSize : num;

    if (nSize != 0) {
        element = new CExoArrayList<uint32_t>[nSize];
        if (element != 0) {
            array_size = nSize;
        } else {
            element = pOld;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }

    for (int i = 0; i < nElementsToCopy; ++i) {
        element[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}
