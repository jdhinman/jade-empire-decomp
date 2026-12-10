// Function: je_crt_0042d270
// Address:  0x0042d270 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:56:37.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042d270
/*
 * Notes:
 * CItemContainer::ClearItems destroys every heap-allocated CSubItem pointer owned by an embedded pointer array at offset 0x14c, releases the pointer buffer itself, and resets the array count and capacity to zero. Parameters: implicit this pointer in ecx (CItemContainer*, with m_pItems at 0x14c, m_nNumItems at 0x150, m_nCapacity at 0x154). When m_pItems is non-null, the method iterates backward from m_nNumItems - 1 down to 0; for each non-null pointer m_pItems[i], it invokes CSubItem::~CSubItem() followed by global operator delete. After all elements are destroyed, it frees the m_pItems pointer array via operator delete and sets m_pItems to NULL. Unconditionally at the end, both m_nNumItems and m_nCapacity are cleared to 0. MSVC 7.1 /O2 holds zero in ebp across the entire routine for both null checks and zero stores.
 */

struct CSubItem {
    ~CSubItem();
};

struct CItemContainer {
    unsigned int m_pad00[83];
    CSubItem** m_pItems;
    int m_nNumItems;
    int m_nCapacity;

    void ClearItems();
};

void CItemContainer::ClearItems() {
    if (m_pItems != 0) {
        for (int i = m_nNumItems - 1; i >= 0; --i) {
            if (m_pItems[i] != 0) {
                delete m_pItems[i];
            }
        }
        delete[] m_pItems;
        m_pItems = 0;
    }
    m_nNumItems = 0;
    m_nCapacity = 0;
}
