// Function: je_crt_0051cbd0
// Address:  0x0051cbd0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:45:53.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cbd0
/*
 * Notes:
 * CGuiControl::RemoveChild (VA 0x0051CBD0, 63 bytes) is a __thiscall hierarchy-management method in the UI/scene control subsystem that detaches a child control from its parent's child array and clears the child's parent pointer. It is called from UI and runtime hierarchy teardown routines including 0x0052B990, 0x00555A70, and 0x0057F940.
 * 
 * Struct layout (this in ECX): +0x28 m_pParent (CGuiControl*), +0x30 m_aChildren (embedded CExoPtrArray with m_nCount at +0x30, m_nAllocated at +0x34, and CGuiControl** m_pElements at +0x38). Parameter: CGuiControl* pChild ([esp+0x04]).
 * 
 * Algorithm and side effects: Performs an inlined linear search over m_aChildren (0 .. m_nCount - 1) comparing each entry against pChild. If found (nIndex != -1), clears pChild->m_pParent to NULL (at pChild+0x28) and removes the slot via a tail call to CExoPtrArray::RemoveAt(nIndex) (0x0057EBE0). If m_nCount <= 0 or pChild is not present, returns without modifying either object.
 * 
 * Edge cases and compiler codegen: Safe when pChild is not a member of m_aChildren (no dereference occurs unless found). Under MSVC .NET 2003 (/O2 /Oy), `add ecx, 0x30` adjusts `this` once to `&m_aChildren`, the inlined Find() preserves the `cmp eax, -1` guard on the found path, and `RemoveAt` is emitted as a sibling tail jump (`mov [esp+0x4], eax; jmp`).
 */

#include "je_common.h"

class CGuiControl;

struct CExoPtrArray {
    int m_nCount;
    int m_nAllocated;
    CGuiControl** m_pElements;

    int Find(CGuiControl* pElement)
    {
        for (int nIndex = 0; nIndex < m_nCount; ++nIndex) {
            if (m_pElements[nIndex] == pElement) {
                return nIndex;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex);
};

class CGuiControl {
public:
    unsigned char m_pad00[0x28];
    CGuiControl* m_pParent;
    unsigned char m_pad2C[0x04];
    CExoPtrArray m_aChildren;

    void RemoveChild(CGuiControl* pChild);
};

void CGuiControl::RemoveChild(CGuiControl* pChild)
{
    int nIndex = m_aChildren.Find(pChild);
    if (nIndex != -1) {
        pChild->m_pParent = 0;
        m_aChildren.RemoveAt(nIndex);
    }
}
