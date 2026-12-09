// Function: je_crt_0057f7b0
// Address:  0x0057f7b0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:41:28.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f7b0
/*
 * Notes:
 * CGuiStatusIconBar::LayoutIcons vertically lays out all active status effect icons on the HUD status icon bar at 37-pixel intervals and updates the special status glow if icon type `7` is present.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiStatusIconBar`, embedding `CExoArrayList<SStatusIconEntry*> m_aIcons` at `+0x4b4` (`m_nNumElements` at `+0x4b4`, `m_pElements` at `+0x4bc`).
 * - Each `SStatusIconEntry` stores `int m_nIconType` at `+0x0` and an embedded `CGuiIconWidget m_IconWidget` at `+0x4` (virtual `SetExtent(const SGuiExtent*)` at vtable `+0x4`).
 * - Stack argument (`__thiscall`, `ret 0x4`): `int bForce` (unused).
 * 
 * Algorithm & Side Effects:
 * - Initializes `bHasSpecial = 0` and iterates `i = 0 .. m_aIcons.m_nNumElements - 1` using checked `CExoArrayList::operator[]` (asserting at `../commoninclude\exobase.h` line `0x72b`).
 * - For each icon entry, constructs a `32x32` (`0x20 x 0x20`) `SGuiExtent` at `(0, i * 0x25)` and applies it via `pEntry->m_IconWidget.SetExtent(&rExt)`.
 * - Sets `bHasSpecial = 1` whenever `pEntry->m_nIconType == 7`.
 * - After laying out all icons, calls `UpdateSpecialGlow()` (`0x57f570`) if `bHasSpecial != 0`.
 * 
 * Compiler Codegen:
 * - Expressing `rExt.m_nTop = i * 0x25` directly causes MSVC 7.1 to strength-reduce the stride-37 offset into `ebx`, zeroing `ebx` before `edi` and matching all 52 instructions (`sub esp, 0x18`).
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiIconWidget {
public:
    virtual ~CGuiIconWidget();
    virtual void SetExtent(const SGuiExtent* pExtent);
};

struct SStatusIconEntry {
    int m_nIconType;
    CGuiIconWidget m_IconWidget;
};

class CGuiStatusIconBar {
public:
    void UpdateSpecialGlow();
    void LayoutIcons(int bForce);

    unsigned char m_padA[0x4b4];
    CExoArrayList<SStatusIconEntry*> m_aIcons;
};

void CGuiStatusIconBar::LayoutIcons(int bForce) {
    int bHasSpecial = 0;
    int nCount = m_aIcons.m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        SStatusIconEntry* pEntry = m_aIcons[i];
        SGuiExtent rExt;
        rExt.m_nLeft = 0;
        rExt.m_nTop = i * 0x25;
        rExt.m_nWidth = 0x20;
        rExt.m_nHeight = 0x20;
        pEntry->m_IconWidget.SetExtent(&rExt);
        if (pEntry->m_nIconType == 7) {
            bHasSpecial = 1;
        }
    }

    if (bHasSpecial != 0) {
        UpdateSpecialGlow();
    }
}
