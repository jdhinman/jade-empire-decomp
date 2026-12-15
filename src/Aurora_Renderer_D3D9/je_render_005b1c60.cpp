// Function: je_render_005b1c60
// Address:  0x005b1c60 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:57:52.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1c60
/*
 * Notes:
 * Reallocation method for a nested Aurora dynamic array (`CExoArrayList<CExoArrayList<uint32_t>>::Allocate(int s)`), used inside the D3D9 renderer subsystem.
 * 
 * Layout & Parameters:
 * Both outer and inner `CExoArrayList` instances are 12 bytes: `+0x00` element buffer pointer (`element`), `+0x04` active element count (`num`), and `+0x08` allocated capacity (`array_size`). Takes `this` in `ECX` and the requested new capacity `s` as a single 32-bit integer stack argument (`ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * 1. Saves the previous `element` pointer (`old`) and computes `nCopy = (s < num) ? s : num`.
 * 2. If `s != 0`, allocates `new CExoUIntArrayList[s]` (size `12*s + 4` with an array-count cookie prefix and SEH-protected `__ehvec_ctor` calling the inner constructor `0x614A30` / destructor `0x5A1A50`). On allocation failure, restores `element = old` and returns immediately without modifying `array_size` or freeing `old`; otherwise sets `array_size = s`.
 * 3. If `s == 0`, zeroes both `array_size` and `element`.
 * 4. Copies `nCopy` inner arrays using the inlined `operator=`: caches `n = other.num`, resets destination `num = 0`, calls inner `Allocate(n)` (`0x59A2D0`), sets `num = n`, and copies `n` 32-bit elements.
 * 5. If `old != NULL`, destroys the old array via `__ehvec_dtor` and frees `old - 4`.
 * 
 * Codegen Details:
 * Caching `other.num` in a local `int n` inside the inlined `operator=` keeps `n` live in `EDI` across the inner `Allocate(n)` call and copy loop, forcing `this` to spill to `[esp+0x10]` (`sub esp, 0xc`) and reproducing the exact 108-instruction register coloring.
 */

#include "je_common.h"

class CExoUIntArrayList {
public:
    uint32_t* element;
    int num;
    int array_size;

    CExoUIntArrayList();
    ~CExoUIntArrayList();

    void Allocate(int s);

    __forceinline CExoUIntArrayList& operator=(const CExoUIntArrayList& other) {
        int n = other.num;
        num = 0;
        Allocate(n);
        num = n;
        for (int i = 0; i < n; i++) {
            element[i] = other.element[i];
        }
        return *this;
    }
};

class CExoUIntArrayListTable {
public:
    CExoUIntArrayList* element;
    int num;
    int array_size;

    void Allocate(int s);
};

void CExoUIntArrayListTable::Allocate(int s) {
    CExoUIntArrayList* old = element;
    int nCopy = s;
    if (nCopy >= num) {
        nCopy = num;
    }

    if (s != 0) {
        element = new CExoUIntArrayList[s];
        if (element != 0) {
            array_size = s;
        } else {
            element = old;
            return;
        }
    } else {
        array_size = 0;
        element = 0;
    }

    for (int i = 0; i < nCopy; i++) {
        element[i] = old[i];
    }

    if (old) {
        delete[] old;
    }
}
