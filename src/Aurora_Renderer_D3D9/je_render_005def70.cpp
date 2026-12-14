// Function: je_render_005def70
// Address:  0x005def70 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:40:01.379Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005def70
/*
 * Notes:
 * Role & Subsystem: Virtual destructor for a derived renderer scene/resource node in Aurora_Renderer_D3D9.cpp (VA 0x005DEF70, 46 bytes), invoked by its scalar deleting destructor thunk at 0x005DF010 (vtable 0x0070A618). Unregisters an embedded back-link member from its owning base node before chaining to the base class destructor.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args). Inherits from CRenderNodeBase (size 0x14, vtable 0x0070A568), which stores a dynamic pointer array CRenderLinkList m_aLinks at +0x04 (m_pElements at +0x04, m_nCount at +0x08, m_nAllocated at +0x0C). At derived offset +0x14 lies CRenderNodeLink m_link containing a CRenderNodeBase* m_pOwner pointer.
 * 
 * Algorithm, Side Effects & Edge Cases: Sets the vftable pointer at [this] to 0x0070A618, then runs the inlined ~CRenderNodeLink() on this+0x14: if m_pOwner is non-null, it materializes a temporary pointer to &m_link on the stack and calls CRenderLinkList::Remove (0x0042157E, passing const CRenderNodeLink*& to Find/RemoveAt) on &m_pOwner->m_aLinks (m_pOwner+0x04). If m_pOwner is null, unlinking is skipped safely. Finally invokes CRenderNodeBase::~CRenderNodeBase (0x005DEA50) to detach remaining child links.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 omits an SEH frame because the member unlinking path is non-throwing, allocates 4 bytes via push ecx for the by-reference pointer argument, computes &m_link with lea eax, [esi+0x14], and chains directly to the base destructor before pop esi / pop ecx / ret.
 */

#include "je_common.h"

struct CRenderNodeLink;

struct CRenderLinkList {
    CRenderNodeLink** m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Remove(CRenderNodeLink* const& pItem) throw();
};

class CRenderNodeBase {
public:
    CRenderLinkList m_aLinks;
    uint32_t m_nReserved;

    virtual ~CRenderNodeBase() throw();
};

struct CRenderNodeLink {
    CRenderNodeBase* m_pOwner;

    ~CRenderNodeLink() throw() {
        if (m_pOwner != 0) {
            m_pOwner->m_aLinks.Remove(this);
        }
    }
};

class CRenderNodeDerived : public CRenderNodeBase {
public:
    CRenderNodeLink m_link;

    virtual ~CRenderNodeDerived();
};

CRenderNodeDerived::~CRenderNodeDerived() {
}
