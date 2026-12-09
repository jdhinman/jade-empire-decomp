// Function: je_crt_00521f30
// Address:  0x00521f30 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:19:03.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521f30
/*
 * Notes:
 * CGuiControl::SetEventHandler registers, updates, or unregisters a GUI event callback entry on a control's event handler array.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiControl`, which embeds a `CExoArrayList<SGuiEventHandler>` at offset `+0x2c` (`m_nNumElements` at `+0x2c`, `m_nArraySize` at `+0x30`, `m_pElements` at `+0x34`).
 * - `SGuiEventHandler` is a 12-byte (`0xc`) record: `void* m_pContext` (`+0x0`), `void* m_pCallback` (`+0x4`), and `int m_nEventId` (`+0x8`).
 * - Stack arguments (`__thiscall`, `ret 0xc`): `int nEventId`, `void* pContext`, `void* pCallback`.
 * 
 * Algorithm & Side Effects:
 * - Iterates `i` from `0` to `m_aEventHandlers.m_nNumElements - 1`, indexing via checked `CExoArrayList::operator[]` (which invokes `g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0)` on out-of-bounds access).
 * - If an entry matches `nEventId`: when `pCallback != 0`, updates `m_pContext` and `m_pCallback` in place and returns; when `pCallback == 0`, removes the entry via `CExoArrayList::RemoveIndex(i)` and returns.
 * - If no matching entry exists and `pCallback != 0`, populates a local 12-byte `SGuiEventHandler` on the stack (`sub esp, 0xc`) and appends it via `CExoArrayList::Add`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 strength-reduces `i * sizeof(SGuiEventHandler)` into a stride-12 induction variable in `edi`, checking `edi < 0` for the signed lower-bound assert guard. Assigning `m_nEventId`, `m_pCallback`, then `m_pContext` reproduces the exact `ecx`/`edx` load and interleaved store order before `Add`.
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

struct SGuiEventHandler {
    void* m_pContext;
    void* m_pCallback;
    int m_nEventId;
};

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

    void Add(const T& elem);
    void RemoveIndex(int nIndex);
};

class CGuiControl {
public:
    void SetEventHandler(int nEventId, void* pContext, void* pCallback);

    unsigned char m_pad[0x2c];
    CExoArrayList<SGuiEventHandler> m_aEventHandlers;
};

void CGuiControl::SetEventHandler(int nEventId, void* pContext, void* pCallback) {
    int nCount = m_aEventHandlers.m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        SGuiEventHandler& rEntry = m_aEventHandlers[i];
        if (rEntry.m_nEventId == nEventId) {
            if (pCallback != 0) {
                rEntry.m_pContext = pContext;
                rEntry.m_pCallback = pCallback;
            } else {
                m_aEventHandlers.RemoveIndex(i);
            }
            return;
        }
    }
    if (pCallback != 0) {
        SGuiEventHandler entry;
        entry.m_nEventId = nEventId;
        entry.m_pCallback = pCallback;
        entry.m_pContext = pContext;
        m_aEventHandlers.Add(entry);
    }
}
