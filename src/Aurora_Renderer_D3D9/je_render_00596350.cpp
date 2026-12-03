// Function: je_render_00596350
// Address:  0x00596350 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:20:16.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596350
/*
 * Notes:
 * Aurora renderer D3D9 scene-graph node destructor (sub_00596350, 196 bytes). Layout: BaseNode intrusive list links at +0x4 (next) / +0x8 (prev) / +0xC (head pointer), padding, ChildNode primary at +0x20, ChildNode list head at +0x24 drained in a while-delete loop (each child dtor unlinks itself, which is why the parent re-reads +0x24 each iteration), large 0x5C0-byte payload (likely transform/bounds/material state), ID3DResource at +0x5E8 released via Release() then nulled. Unlink sequence: if head and this==*head then *head=next; if prev then prev->next=next; if next then next->prev=prev; null all three. For modders porting Jade Empire Special Edition scenes: this is the safe teardown path for render nodes holding D3D resources -- reuse the drain-then-unlink order when detaching custom nodes, otherwise the intrusive list keeps dangling +0x24 heads and the D3D resource at +0x5E8 leaks. Child type destruction goes through je_render_00593690 with global operator delete je_crt_006b2306, so custom children must keep a non-virtual thiscall dtor plus matching delete to preserve the call pattern.
 */

#include "je_common.h"

struct ID3DResource {
    virtual int32_t __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
};

struct ChildNode {
    ~ChildNode();
};

struct BaseNode {
    virtual ~BaseNode() {}
    BaseNode* m_pNext;
    BaseNode* m_pPrev;
    BaseNode** m_ppHead;
};

struct sub_00596350 : public BaseNode {
    uint32_t m_pad10[4];
    ChildNode* m_pPrimary;
    ChildNode* m_pList;
    uint8_t m_pad28[0x5c0];
    ID3DResource* m_pResource;

    virtual ~sub_00596350();
};
sub_00596350::~sub_00596350() {
    if (m_pResource != 0) {
        m_pResource->Release();
        m_pResource = 0;
    }
    while (m_pList != 0) {
        delete m_pList;
    }
    delete m_pPrimary;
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
