// Function: je_crt_0051ad70
// Address:  0x0051ad70 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:33:04.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ad70
/*
 * Notes:
 * CGuiPanelRegistry::RouteEvent locates a registered GUI panel matching the target panel ID carried in an incoming dispatch event and forwards the event payload to it.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiPanelRegistry`, storing `CExoArrayList<CGuiManagedPanel*> m_aPanels` at `+0x4` (`m_nNumElements` at `+0x4`, `m_pElements` at `+0xc`).
 * - Stack argument (`__thiscall`, `ret 0x4`): `SGuiDispatchEvent* pEvent`, which holds `SGuiSenderInfo* m_pSender` at `+0x18` (`SGuiPanelId m_TargetId` at `+0x8`) and `void* m_pPayload` at `+0x1c`.
 * - Each `CGuiManagedPanel` stores `SGuiPanelId m_PanelId` at `+0x4` and exposes `int DispatchPayload(void*)`.
 * 
 * Algorithm & Side Effects:
 * - Copies `pEvent->m_pSender->m_TargetId` into a local `SGuiPanelId` via its self-assignment-guarded `operator=`.
 * - Iterates `m_aPanels[0..nCount-1]` using checked `CExoArrayList::operator[]` (asserting on out-of-bounds at `../commoninclude\exobase.h` line `0x72b`).
 * - On the first panel whose `m_PanelId` equals `targetId`, caches `pEvent->m_pPayload`, invokes `m_aPanels[i]->DispatchPayload(pPayload)` (with a second bounds-checked `operator[]`), and breaks to return its result; returns `0` if no panel matches.
 * 
 * Compiler Codegen:
 * - Declaring `int nResult = 0` before `targetId` and using `break` instead of early `return` keeps `nResult = 0` live in `ecx` across the empty-list skip (`jle`) and produces the exact 73-instruction two-epilogue layout.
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

struct SGuiPanelId {
    int m_nValue;

    SGuiPanelId& operator=(const SGuiPanelId& rhs) {
        if (this != &rhs) {
            m_nValue = rhs.m_nValue;
        }
        return *this;
    }
};

struct SGuiSenderInfo {
    unsigned char m_pad[0x8];
    SGuiPanelId m_TargetId;
};

struct SGuiDispatchEvent {
    unsigned char m_pad[0x18];
    SGuiSenderInfo* m_pSender;
    void* m_pPayload;
};

class CGuiManagedPanel {
public:
    int DispatchPayload(void* pPayload);

    unsigned char m_pad[0x4];
    SGuiPanelId m_PanelId;
};

class CGuiPanelRegistry {
public:
    int RouteEvent(SGuiDispatchEvent* pEvent);

    unsigned char m_pad[0x4];
    CExoArrayList<CGuiManagedPanel*> m_aPanels;
};

int CGuiPanelRegistry::RouteEvent(SGuiDispatchEvent* pEvent) {
    int nResult = 0;
    SGuiPanelId targetId;
    targetId = pEvent->m_pSender->m_TargetId;

    int nCount = m_aPanels.m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        if (m_aPanels[i]->m_PanelId.m_nValue == targetId.m_nValue) {
            void* pPayload = pEvent->m_pPayload;
            nResult = m_aPanels[i]->DispatchPayload(pPayload);
            break;
        }
    }
    return nResult;
}
