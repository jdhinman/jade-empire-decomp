// Function: je_crt_0056ea50
// Address:  0x0056ea50 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:52:44.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ea50
/*
 * Notes:
 * Configures a GUI icon widget's embedded resource renderer and updates its layout bounds (`CGuiIconWidget::SetIconAndBounds` in `Engine_Runtime_CRT.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CGuiIconWidget*`, in `ecx`): widget instance containing an embedded `CGuiIconRenderer` subobject at `+0x1c8` and a 16-byte bounds rectangle at `+0x4`.
 * - `pIconResRef` (`const CResRef*`, `[esp+0x4]`): resource reference pointer forwarded to `CGuiIconRenderer::SetResource`.
 * - `nWidth` (`int`, `[esp+0x8]`): horizontal size/position parameter forwarded to `SetBounds`.
 * - `nHeight` (`int`, `[esp+0xc]`): vertical size/position parameter forwarded to `SetBounds` (callee cleans 12 bytes via `ret 0xc`).
 * 
 * Algorithm & Side Effects:
 * - Calls `m_iconRenderer.SetResource(pIconResRef, 0)` (`0x526b70`) on the embedded subobject at `this + 0x1c8` with flag `0` (updating the subobject's `CResRef` at `+0x40`).
 * - Then invokes `this->SetBounds(nWidth, nHeight)` (`0x56e8f0`) to update the widget's 16-byte geometry/bounds at `this + 0x4`.
 * 
 * Edge Cases & Invariants:
 * - Assumes `this` and `pIconResRef` are valid pointers; does not perform null checks before delegating.
 * 
 * Codegen Notes:
 * - MSVC 7.1 `/O2` saves `this` in `esi`, computes `&this->m_iconRenderer` via `lea ecx, [esi+0x1c8]`, pushes `0` and `pIconResRef` for the first `__thiscall`, then reloads `nHeight` (`[esp+0x10]`) and `nWidth` (`[esp+0xc]`) into `ecx`/`edx` for the second `__thiscall`.
 */

#include "je_common.h"

class CGuiIconRenderer {
public:
    void SetResource(const CResRef* pResRef, int bForceReload);
};

class CGuiIconWidget {
public:
    unsigned char m_pad00[0x1c8];
    CGuiIconRenderer m_iconRenderer;

    void SetBounds(int nWidth, int nHeight);
    void SetIconAndBounds(const CResRef* pIconResRef, int nWidth, int nHeight);
};

void CGuiIconWidget::SetIconAndBounds(const CResRef* pIconResRef, int nWidth, int nHeight)
{
    m_iconRenderer.SetResource(pIconResRef, 0);
    SetBounds(nWidth, nHeight);
}
