// Function: je_game_0068e390
// Address:  0x0068e390 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:14.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e390
/*
 * Notes:
 * Purpose: Traverses up to nCount linked nodes starting at pNode, invokes virtual slot 1 (vtable+0x04) with nArg on matching nodes, advances via virtual slot 6 (vtable+0x18), and returns the count of matched nodes. Struct offsets on CNode: +0x00 vtable pointer (slot 1 at +0x04 takes one int argument via __thiscall; slot 6 at +0x18 takes no args and returns CNode*), +0x04 int m_nType (checked for 1, 2, or 4, followed by an inner != 3 guard). ABI & codegen rationale: __stdcall with 3 stack arguments (ret 0xc). Initializing a local cursor CNode* pCur = pNode before nApplied=0 and the for-loop causes MSVC .NET 2003 (/O2) to preserve and load esi before the nCount <= 0 guard (test eax, eax; jle), while shrink-wrapping ebx (nArg) and ebp (countdown loop counter) inside the entered-loop block. Edge cases: returns 0 without dereferencing pNode when nCount <= 0; when nCount > 0, every visited node returned by GetNext() is assumed non-null.
 */

#include "je_common.h"

class CNode {
public:
    virtual void VFunc0() {}
    virtual void VFunc1(int arg) {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual CNode* GetNext() { return 0; }

    int m_nType;
};

int __stdcall sub_0068e390(CNode* pNode, int nCount, int nArg) {
    CNode* pCur = pNode;
    int nApplied = 0;
    for (int i = 0; i < nCount; ++i) {
        if (pCur->m_nType == 1 || pCur->m_nType == 2 || pCur->m_nType == 4) {
            if (pCur->m_nType != 3) {
                pCur->VFunc1(nArg);
                ++nApplied;
            }
        }
        pCur = pCur->GetNext();
    }
    return nApplied;
}
