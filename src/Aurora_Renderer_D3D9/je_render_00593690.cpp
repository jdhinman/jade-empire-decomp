// Function: je_render_00593690
// Address:  0x00593690 (416 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:20:11.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593690
/*
 * Notes:
 * CRenderNodeBucket::~CRenderNodeBucket() is the destructor for a D3D9 renderer intrusive-list container node that inherits from CRenderListNode and owns three intrusive doubly-linked lists of child CRenderListNode instances.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CRenderNodeBucket* inheriting CRenderListNode:
 *   - +0x00: vftable pointer (set to CRenderNodeBucket vftable 0x7020f8 on entry, reset to base CRenderListNode vftable 0x7050a4 on base destruction).
 *   - +0x04: CRenderListNode* m_pNext
 *   - +0x08: CRenderListNode* m_pPrev
 *   - +0x0c: CRenderListNode** m_ppHead (pointer to owning list head pointer)
 *   - +0x28: CRenderListNode* m_pHeadA (first owned child list head)
 *   - +0x30: CRenderListNode* m_pHeadB (second owned child list head)
 *   - +0x38: CRenderListNode* m_pHeadC (third owned child list head)
 * 
 * Algorithm & Side Effects:
 * - Sets the derived vftable pointer and calls Unlink() to detach this bucket from any parent list: if m_ppHead != 0 && this == *m_ppHead, advances *m_ppHead = m_pNext; stitches m_pPrev->m_pNext and m_pNext->m_pPrev; zeroes m_pNext, m_pPrev, and m_ppHead.
 * - Drains each of the three child lists in order (m_pHeadA, m_pHeadB, m_pHeadC) via `while (m_pHeadX != 0) delete m_pHeadX;`. Each `delete` runs the inlined non-virtual ~CRenderListNode(), which restores the base vftable, unlinks the head node (updating m_pHeadX through m_ppHead), and frees it via operator delete.
 * - Executes the base ~CRenderListNode() epilogue (restoring base vftable 0x7050a4 and unlinking again) under C++ EH (fs:0x0).
 * 
 * Codegen Details:
 * - Writing `this == *m_ppHead` matches the exact `cmp reg, DWORD PTR [ptr]` operand order across all five inlined Unlink() expansions, yielding 153/153 exact instructions.
 */

class CRenderListNode {
public:
    CRenderListNode* m_pNext;
    CRenderListNode* m_pPrev;
    CRenderListNode** m_ppHead;

    virtual void OnRemove();

    void Unlink() {
        if (m_ppHead != 0 && this == *m_ppHead) {
            *m_ppHead = m_pNext;
        }
        if (m_pPrev != 0) {
            m_pPrev->m_pNext = m_pNext;
        }
        if (m_pNext != 0) {
            m_pNext->m_pPrev = m_pPrev;
        }
        m_pNext = 0;
        m_pPrev = 0;
        m_ppHead = 0;
    }

    ~CRenderListNode() {
        Unlink();
    }
};

class CRenderNodeBucket : public CRenderListNode {
public:
    uint8_t m_pad10[0x18];
    CRenderListNode* m_pHeadA;
    uint32_t m_nCountA;
    CRenderListNode* m_pHeadB;
    uint32_t m_nCountB;
    CRenderListNode* m_pHeadC;
    uint32_t m_nCountC;

    virtual void OnRemove();
    ~CRenderNodeBucket();
};

CRenderNodeBucket::~CRenderNodeBucket() {
    Unlink();

    while (m_pHeadA != 0) {
        delete m_pHeadA;
    }
    while (m_pHeadB != 0) {
        delete m_pHeadB;
    }
    while (m_pHeadC != 0) {
        delete m_pHeadC;
    }
}
