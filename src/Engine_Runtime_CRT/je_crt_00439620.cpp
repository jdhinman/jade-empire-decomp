// Function: je_crt_00439620
// Address:  0x00439620 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:23:12.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439620
/*
 * Notes:
 * Constructor for an extended array-list object. It zeroes the 12-byte list header through the base constructor, allocates five slots, then clears an extra dword at +0x14. Two padding dwords sit between the header and that extra field, so the object is at least 0x18 bytes. The base destructor is non-trivial, which is why the constructor carries an EH frame. EDI is used as a shared zero for the header stores and the trailing extra field. The constructor returns this in EAX. Mods that interpret +0x14 as a count, owner id, or flag should treat the constructed value as zero until a later setter writes it. Allocate(5) is the same default capacity as the sibling list constructor at 0x004353f0; changing one without the other will desynchronize those two list types.
 */

#include "je_common.h"
struct BaseList {
    int m_nNum;
    int m_nAllocated;
    void* m_pElements;
    BaseList() { m_nNum = 0; m_nAllocated = 0; m_pElements = 0; }
    ~BaseList();
};
struct CExoArrayListB : BaseList {
    int m_pad0;
    int m_pad1;
    int m_nExtra;
    CExoArrayListB();
    void Allocate(int nSize);
};
CExoArrayListB::CExoArrayListB() {
    Allocate(5);
    m_nExtra = 0;
}
