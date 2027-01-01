// Function: je_crt_004353f0
// Address:  0x004353f0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:11.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004353f0
/*
 * Notes:
 * Constructor for a CExoArrayList-like container. The 12-byte header at +0/+4/+8 is zeroed by the base constructor, then Allocate(5) reserves five element slots. The base destructor is non-trivial, so the derived constructor uses an EH frame and will destroy the list if Allocate throws. The constructor returns this in EAX. The initial capacity of 5 is a hardcoded default for this particular list type; other lists pass a different size or skip Allocate. Mods that need a larger default can change the constant, but every constructed instance will allocate that many elements up front. The header layout matches the engine array list: element count, allocated count, and data pointer. Callers must eventually destroy the object so the backing buffer is released.
 */

#include "je_common.h"
struct BaseList {
    int m_nNum;
    int m_nAllocated;
    void* m_pElements;
    BaseList() { m_nNum = 0; m_nAllocated = 0; m_pElements = 0; }
    ~BaseList();
};
struct CExoArrayList : BaseList {
    CExoArrayList();
    void Allocate(int nSize);
};
CExoArrayList::CExoArrayList() {
    Allocate(5);
}
