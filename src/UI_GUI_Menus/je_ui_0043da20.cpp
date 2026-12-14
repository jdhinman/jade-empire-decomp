// Function: je_ui_0043da20
// Address:  0x0043da20 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:13:30.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043da20
/*
 * Notes:
 * Weighted random action selector `CGuiWeightedActionSelector::SelectWeightedAction()` in the UI/menu controller subsystem (`UI_GUI_Menus.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the selector/controller object (`__thiscall`, 0 stack arguments).
 *   - Offset `+0x48`: `float m_aActionWeights[6]` — six-entry floating-point weight array populated from the object's base weight configuration (`+0x30..+0x44`) and retained as member state.
 * - Local stack frame (`0x18` bytes): `float aCumulativeWeights[6]`, holding the prefix-summed distribution used for random sampling.
 * 
 * Algorithm and callees:
 * 1. Calls `ComputeActionWeights(m_aActionWeights)` (`__thiscall` on `this`, passing `&this->m_aActionWeights[0]` in `EDI`) to compute and store the six current action weights.
 * 2. Calls `BuildCumulativeWeights(m_aActionWeights, aCumulativeWeights, 6)` (`__thiscall` on `this`) to accumulate the 6-element cumulative distribution into the stack buffer.
 * 3. Calls `SampleCumulativeWeights(aCumulativeWeights, 6)` (`__thiscall` on `this`), which draws a uniform random float via `rand() * (1.0f / 32767.0f)` and selects the corresponding bin index, returning the result in `EAX`.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy /GS`), the 24-byte local `float[6]` buffer does not trigger a `/GS` stack cookie (VC7.1 only inserts cookies for local `char` buffers >= 5 bytes). `this` is preserved in `ESI` and `&this->m_aActionWeights` in `EDI` across all three `__thiscall` invocations, with `ECX` reused directly for the first call and reloaded from `ESI` before the second and third calls.
 */

class CGuiWeightedActionSelector {
public:
    unsigned char m_pad00[0x48];
    float m_aActionWeights[6];

    void ComputeActionWeights(float* pOutWeights);
    void BuildCumulativeWeights(const float* pWeights, float* pOutCumulative, int nCount);
    int SampleCumulativeWeights(const float* pCumulative, int nCount);

    int SelectWeightedAction();
};

int CGuiWeightedActionSelector::SelectWeightedAction() {
    float aCumulativeWeights[6];
    ComputeActionWeights(m_aActionWeights);
    BuildCumulativeWeights(m_aActionWeights, aCumulativeWeights, 6);
    return SampleCumulativeWeights(aCumulativeWeights, 6);
}
