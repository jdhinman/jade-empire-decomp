// Function: je_crt_0056e820
// Address:  0x0056e820 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:40:36.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e820
/*
 * Notes:
 * Subsystem & Role:
 * UI element registration helper (`CUIRenderManager::RegisterElement`, `__thiscall`, 54 bytes) used across the UI/renderer subsystem to deduplicate and register active `CUIElement` instances into a manager-owned `CExoArrayList` before notifying the element via its virtual callback.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `EDI`): pointer to `CUIRenderManager`, containing `CExoArrayList<CUIElement*> m_lstElements` at offset `+0x1004` (`m_nNumElements` at `+0x1004`, `m_nArraySize` at `+0x1008`, `m_pElements` at `+0x100C`).
 * - `pElement` (`[esp+0x4]` -> `ESI`): nullable pointer to a polymorphic `CUIElement` whose vtable pointer sits at `+0x00` (with virtual notification slot 1 at `vtable+0x04`) and whose state/payload field starts at `+0x04`.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null `pElement`; if null, returns immediately with no side effects.
 * 2. Calls `FindElement(pElement)` (`0x56e280`) to scan `m_lstElements` linearly.
 * 3. If `FindElement` returns a negative index (`< 0`), appends `pElement` to `m_lstElements` via `CExoArrayList<CUIElement*>::Add(const T&)` (`0x4064a0`), passing the address of the parameter slot (`[esp+0xc]`).
 * 4. Unconditionally invokes virtual method `pElement->OnRegistered(&pElement->m_nState)` (`vtable[1]`) passing `pElement + 0x4`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`. Crucially, because `CExoArrayList<T>::Add(const T&)` is defined in the header (`exobase.h`) within the same translation unit, MSVC's interprocedural alias analysis proves `Add` never mutates `pElement` through the `const T&` argument even though `Add` is not inlined; consequently, `pElement` remains cached in `ESI` across the call instead of being reloaded from the stack.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* sFileName, const char* sComment);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CUIElement {
public:
    virtual ~CUIElement();
    virtual void OnRegistered(void* pData);

    int32_t m_nState;
};

template <typename T>
class CExoArrayList {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;

    void Allocate(int32_t nSize);

    void Add(const T& element) {
        if (m_nNumElements > m_nArraySize) {
            g_pExoBase->m_pcExoDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 16);
        }
        m_pElements[m_nNumElements] = element;
        m_nNumElements++;
    }
};

class CUIRenderManager {
public:
    unsigned char m_pad00[0x1004];
    CExoArrayList<CUIElement*> m_lstElements;

    int32_t FindElement(CUIElement* pElement);
    void RegisterElement(CUIElement* pElement);
};

void CUIRenderManager::RegisterElement(CUIElement* pElement) {
    if (pElement != 0) {
        if (FindElement(pElement) < 0) {
            m_lstElements.Add(pElement);
        }
        pElement->OnRegistered(&pElement->m_nState);
    }
}
