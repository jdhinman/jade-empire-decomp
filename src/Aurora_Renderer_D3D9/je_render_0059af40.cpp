// Function: je_render_0059af40
// Address:  0x0059af40 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:34:41.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059af40
/*
 * Notes:
 * Default constructor of the 0x30-byte renderer SubObj allocated by the material constructor at 0059be30. It constructs two 12-byte dynamic arrays at +0x18 and +0x24. Each array constructor writes count, capacity, and data pointer in that order, then calls Allocate(0) so the buffer starts empty. After both arrays exist, the six leading dwords at +0x00 through +0x14 are zeroed. The arrays have destructors, so SEH state is 0 while the second array is built and the leading fields are cleared. The constructor returns this. Modders must keep the array layout pData/num/alloc and the +0x18/+0x24 offsets; the parent object stores this SubObj at its +0x30 slot and assumes both arrays are empty but valid after construction.
 */

#include "je_common.h"
class CArr12 {
public:
    void* m_pData;
    int m_nNum;
    int m_nAlloc;
    void Allocate(int n);
    CArr12() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(0);
    }
    ~CArr12();
};
class C59af40 {
public:
    int m_n00, m_n04, m_n08, m_n0c, m_n10, m_n14;
    CArr12 m_arr18;
    CArr12 m_arr24;
    C59af40();
};
C59af40::C59af40() {
    m_n00 = 0; m_n04 = 0; m_n08 = 0; m_n0c = 0; m_n10 = 0; m_n14 = 0;
}
