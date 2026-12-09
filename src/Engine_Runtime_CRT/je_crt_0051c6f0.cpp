// Function: je_crt_0051c6f0
// Address:  0x0051c6f0 (635 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:26:56.912Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c6f0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiPanel::RefreshControlSubLayouts (__thiscall, 0 stack args) in the Aurora GUI layout/panel subsystem. Iterates over the panel's child control array and refreshes sub-control layout rectangles and attached child data widgets.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EDI): CGuiPanel containing `CExoArrayList<CGuiControl*> m_controls` at +0x30 (`m_nCount` at +0x30, `m_nAllocated` at +0x34, `m_pElements` at +0x38).
 * - CGuiControl virtual table: `GetChildData()` at +0x10 (slot 4), `GetSecondarySubCtrl()` at +0x40 (slot 16), `GetPrimarySubCtrl()` at +0x48 (slot 18).
 * - CGuiSubControl: `m_rect` at +0x04 (exposed via inline `GetRect()`), virtual `ApplyRect(const CGuiRect*, CGuiSubControl*)` at +0x6c (slot 27).
 * 
 * Algorithm & Side Effects:
 * Loops `i` from 0 to `m_controls.m_nCount - 1`, accessing `m_controls[i]` through bounds-checked `CExoArrayList::operator[]` (asserting via `g_pExoBase->m_pDebug` at `../commoninclude\exobase.h` line 0x72b). For each non-null control, if `GetPrimarySubCtrl()` is non-null it calls `ApplyRect(GetRect(), subCtrl)` on the primary sub-control; otherwise if `GetSecondarySubCtrl()` is non-null it does the same on the secondary sub-control. Finally, if `GetChildData()` is non-null it passes the returned pointer to `__cdecl ProcessGuiChildData`.
 * 
 * Codegen Details:
 * Using an inline `GetRect()` getter on `CGuiSubControl` reproduces MSVC 7.1's exact argument evaluation order, `ebp`/`[esp+0x10]` spill assignment, and shared `add eax,4; mov ecx,ebx; push eax; call [ebp+0x6c]` tail block across both branches.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiSubControl {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void ApplyRect(const CGuiRect* pRect, CGuiSubControl* pSource); // +0x6c (slot 27)

    CGuiRect m_rect; // +0x04

    const CGuiRect* GetRect() { return &m_rect; }
};

struct CGuiChildData;
extern void ProcessGuiChildData(CGuiChildData* pData);

struct CGuiControl {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual CGuiChildData* GetChildData();           // +0x10 (slot 4)
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual CGuiSubControl* GetSecondarySubCtrl();   // +0x40 (slot 16)
    virtual void VFunc17();
    virtual CGuiSubControl* GetPrimarySubCtrl();     // +0x48 (slot 18)
};

struct CGuiPanel {
    unsigned char m_pad00[0x30];
    CExoArrayList<CGuiControl*> m_controls;          // +0x30

    void RefreshControlSubLayouts();
};

void CGuiPanel::RefreshControlSubLayouts() {
    for (int i = 0; i < m_controls.m_nCount; i++) {
        if (m_controls[i] != 0) {
            if (m_controls[i]->GetPrimarySubCtrl() != 0) {
                m_controls[i]->GetPrimarySubCtrl()->ApplyRect(
                    m_controls[i]->GetPrimarySubCtrl()->GetRect(),
                    m_controls[i]->GetPrimarySubCtrl());
            } else if (m_controls[i]->GetSecondarySubCtrl() != 0) {
                m_controls[i]->GetSecondarySubCtrl()->ApplyRect(
                    m_controls[i]->GetSecondarySubCtrl()->GetRect(),
                    m_controls[i]->GetSecondarySubCtrl());
            }

            if (m_controls[i]->GetChildData() != 0) {
                ProcessGuiChildData(m_controls[i]->GetChildData());
            }
        }
    }
}
