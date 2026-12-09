// Function: je_crt_0056bbc0
// Address:  0x0056bbc0 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:20:08.019Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056bbc0
/*
 * Notes:
 * CGuiStyleListPanel::OnItemHighlight sets the highlight text color of a GUI list item based on whether the corresponding module style entry has a valid StrRef or non-empty tag string.
 * 
 * Parameters and Structure Layout:
 * - `pControl` (`[esp+0x4]`, `__thiscall`, 2 stack args `ret 0x8`, unused `this` and `nUnused`): `CGuiControlBase*` exposing virtual `AsListItem()` at vtable slot 18 (`+0x48`).
 * - `CGuiListItem`: holds `int m_nEntryIndex` at `+0x4C` and an embedded `CGuiTextRenderer m_textRenderer` at `+0x28C` whose `SetColor(const Vector3&)` lives at `0x5276a0`.
 * - `g_pGameApp->m_pModule` (`+0xA0`): `CGameModule*` containing `CExoArrayList<CStyleSlotEntry*> m_aStyleEntries` at `+0x2E4`.
 * - `CStyleSlotEntry`: holds `char* m_szTag` at `+0x0` and `int m_nStrRef` at `+0xC`.
 * 
 * Algorithm and Side Effects:
 * 1. Returns immediately if `pControl` is null or `pControl->AsListItem()` returns null.
 * 2. Fetches `pEntry = g_pGameApp->m_pModule->m_aStyleEntries[pItem->m_nEntryIndex]` using the bounds-checked `CExoArrayList::operator[]` (which asserts via `../commoninclude\exobase.h` line `0x72b` if out of range).
 * 3. If `pEntry->m_nStrRef == -1` and `(!pEntry->m_szTag || pEntry->m_szTag[0] == '\0')`, constructs `Vector3(0.5f, 0.5f, 0.91f)` (`0x3f000000`, `0x3f000000`, `0x3f68f5c3`) and calls `pItem->m_textRenderer.SetColor(color)`. Otherwise passes `Vector3(0.91f, 0.91f, 0.91f)`.
 * 
 * Edge Cases and Compiler Details:
 * - MSVC 7.1 reserves a 12-byte stack frame for the local `Vector3`, shrink-wraps `push ebx`, `push esi`, and `push edi` past the early-return checks, and merges the shared `color.z = 0.91f` store (`mov DWORD PTR [esp+0x18], 0x3f68f5c3`) into the common tail right before `SetColor`.
 */

#include "je_common.h"

struct CDebugService {
    void Assert(int nLine, const char* szFile, int nExtra);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CStyleSlotEntry {
    char* m_szTag;
    unsigned char m_pad04[0x8];
    int m_nStrRef;
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGameModule {
    unsigned char m_pad00[0x2e4];
    CExoArrayList<CStyleSlotEntry*> m_aStyleEntries;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameModule* m_pModule;
};

extern CGameApp* g_pGameApp;

struct CGuiTextRenderer {
    void SetColor(const Vector3& color);
};

struct CGuiListItem {
    unsigned char m_pad00[0x4c];
    int m_nEntryIndex;
    unsigned char m_pad50[0x23c];
    CGuiTextRenderer m_textRenderer;
};

struct CGuiControlBase {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual CGuiListItem* AsListItem();
};

class CGuiStyleListPanel {
public:
    void OnItemHighlight(CGuiControlBase* pControl, int nUnused);
};

void CGuiStyleListPanel::OnItemHighlight(CGuiControlBase* pControl, int nUnused) {
    if (!pControl) {
        return;
    }

    CGuiListItem* pItem = pControl->AsListItem();
    if (!pItem) {
        return;
    }

    CStyleSlotEntry* pEntry = g_pGameApp->m_pModule->m_aStyleEntries[pItem->m_nEntryIndex];
    if (pEntry->m_nStrRef == -1 && (!pEntry->m_szTag || pEntry->m_szTag[0] == '\0')) {
        Vector3 color;
        color.x = 0.5f;
        color.y = 0.5f;
        color.z = 0.91f;
        pItem->m_textRenderer.SetColor(color);
    } else {
        Vector3 color;
        color.x = 0.91f;
        color.y = 0.91f;
        color.z = 0.91f;
        pItem->m_textRenderer.SetColor(color);
    }
}
