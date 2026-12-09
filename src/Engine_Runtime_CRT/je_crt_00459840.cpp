// Function: je_crt_00459840
// Address:  0x00459840 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:36:06.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459840
/*
 * Notes:
 * Role / Subsystem:
 * `ApplyTopControlState` reads the topmost entry of the global control-state stack (`g_aControlStateStack`) and synchronizes the client application's active input mode via `CClientExoApp::SetInputMode` (`0x0040A480`). Invoked by stack push/pop management code such as `0x00459930`.
 * 
 * Parameters & Key Struct Offsets:
 * - Free 0-argument function (`cdecl`, no stack args).
 * - Global `g_aControlStateStack` (`0x0076C634`): `CExoArrayList<SControlStateEntry>` with `m_nNumElements` at `0x0076C634`, `m_nArraySize` at `0x0076C638`, and `m_pElements` at `0x0076C63C`. Each `SControlStateEntry` is 8 bytes (`m_nControlState` at `+0x0`, `m_nContextData` at `+0x4`).
 * - Global `g_pExoBase` (`0x0076C588`): engine singleton providing `m_pDebug` at `+0x8` for `CExoDebug::Assert` (`0x006531F0`).
 * - Global `g_pClientExoApp` (`0x0076C924`): client application singleton whose `SetInputMode(int32_t)` updates the active input state.
 * 
 * Algorithm & Edge Cases:
 * Returns immediately if `g_aControlStateStack.m_nNumElements <= 0`. Otherwise indexes the top element `[m_nNumElements - 1]` through `CExoArrayList::operator[]` (preserving the standard `exobase.h:0x72B` bounds assertion) and translates `m_nControlState` through a 7-entry jump table at `0x0045990C`: `0 -> 1`, `1 -> 0`, `3 -> 2`, `4 -> 3`, `5 -> 6`, `6 -> 4`, and `default` (including `2` and any value `> 6`) `-> 5`, then invokes `g_pClientExoApp->SetInputMode(nMode)`.
 * 
 * Compiler Codegen:
 * Placing the single `g_pClientExoApp->SetInputMode(nMode)` call after the `switch` causes MSVC 7.1 `/O2` to assign the mapped constant into `eax` per case and tail-duplicate the short epilogue (`mov ecx, g_pClientExoApp; push eax; call SetInputMode; pop esi; ret`) into every branch, matching all 62 instructions with zero stack delta.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SControlStateEntry {
    int32_t m_nControlState;
    int32_t m_nContextData;
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CClientExoApp {
    void SetInputMode(int32_t nMode);
};

extern CExoArrayList<SControlStateEntry> g_aControlStateStack;
extern CClientExoApp* g_pClientExoApp;

void ApplyTopControlState() {
    if (g_aControlStateStack.m_nNumElements <= 0) {
        return;
    }

    int32_t nMode;
    switch (g_aControlStateStack[g_aControlStateStack.m_nNumElements - 1].m_nControlState) {
    case 0:
        nMode = 1;
        break;
    case 1:
        nMode = 0;
        break;
    case 3:
        nMode = 2;
        break;
    case 4:
        nMode = 3;
        break;
    case 5:
        nMode = 6;
        break;
    case 6:
        nMode = 4;
        break;
    default:
        nMode = 5;
        break;
    }
    g_pClientExoApp->SetInputMode(nMode);
}
