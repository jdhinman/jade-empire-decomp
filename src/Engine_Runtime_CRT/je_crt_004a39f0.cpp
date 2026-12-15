// Function: je_crt_004a39f0
// Address:  0x004a39f0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:57:05.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a39f0
/*
 * Notes:
 * Subsystem: Engine Runtime / Resource Link Registration (Engine_Runtime_CRT.cpp).
 * Role: CRenderResourceLink::CRenderResourceLink constructor initializes m_pOwner and, when pOwner is non-null, appends this link pointer to the owner's CExoArrayList of registered resource links. Called by renderer subsystems (e.g., 0x0060D2F0, 0x0060DB00, 0x00610BD0) when attaching child or observer links to a parent resource owner.
 * 
 * Parameters & Struct Layout (__thiscall constructor, ret 0x4, returns this in EAX):
 * - this (ECX -> EDI): CRenderResourceLink
 *   +0x00: m_pOwner (CRenderResourceOwner*) — pointer to the owning container.
 * - pOwner (CRenderResourceOwner*): optional owner pointer (may be NULL).
 *   +0x00: m_nHeader (uint32_t)
 *   +0x04: m_aLinks (CExoArrayList<CRenderResourceLink*>):
 *     +0x00 (owner+0x04): m_pElement (CRenderResourceLink**)
 *     +0x04 (owner+0x08): m_nNum (int)
 *     +0x08 (owner+0x0C): m_nArraySize (int)
 * 
 * Algorithm & Codegen:
 * Stores pOwner into m_pOwner. If pOwner != NULL, executes an inlined CExoArrayList::Add(this): when m_nNum == m_nArraySize, grows capacity to m_nArraySize ? m_nArraySize * 2 : 8 via CExoArrayList::Allocate (0x0041FE86), then writes this at m_pElement[m_nNum] and increments m_nNum (add DWORD PTR [esi+0x4], 1 under MSVC 7.1 /O2 /G7). Returns this in EAX.
 */

#include "je_common.h"

class CRenderResourceLink;

template <typename T>
class CExoArrayList {
public:
    T* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);

    void Add(T elem) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = elem;
        m_nNum++;
    }
};

class CRenderResourceOwner {
public:
    uint32_t m_nHeader;
    CExoArrayList<CRenderResourceLink*> m_aLinks;
};

class CRenderResourceLink {
public:
    CRenderResourceOwner* m_pOwner;

    CRenderResourceLink(CRenderResourceOwner* pOwner);
};

CRenderResourceLink::CRenderResourceLink(CRenderResourceOwner* pOwner)
    : m_pOwner(pOwner)
{
    if (pOwner != 0) {
        pOwner->m_aLinks.Add(this);
    }
}
