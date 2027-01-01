// Function: je_anim_004e5f50
// Address:  0x004e5f50 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:09.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e5f50
/*
 * Notes:
 * Constructor for the gem-table manager. The object begins with a 12-byte CExoArrayList base whose count, allocated size, and element pointer are zeroed. Because that base has a non-trivial destructor, the constructor installs an EH frame, marks state 0, and then calls LoadGemTable (0x004e5830) to populate the array from items.2da and gems.2da. The constructor returns this in EAX. If LoadGemTable throws, unwind destroys the base list. Mods that hook LoadGemTable run after the empty list is established, so they can inspect a valid zeroed array header. The three header fields must stay at +0/+4/+8; inserting members before the load call would change both the zeroing stores and the EH spill of this.
 */

#include "je_common.h"
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    void* m_pElements;
    CExoArrayList() { m_nNum = 0; m_nAllocated = 0; m_pElements = 0; }
    ~CExoArrayList();
};
struct CGemTableManager : CExoArrayList {
    CGemTableManager();
    void LoadGemTable();
};
CGemTableManager::CGemTableManager() {
    LoadGemTable();
}
