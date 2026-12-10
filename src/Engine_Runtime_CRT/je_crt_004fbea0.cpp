// Function: je_crt_004fbea0
// Address:  0x004fbea0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:05:48.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbea0
/*
 * Notes:
 * CModelPart::UpdateHighlightTint sets a red or white tint fade on an actor model part based on its highlight state and triggers a visual refresh.
 * 
 * Parameters: None (implicit this in ECX).
 * 
 * Key fields on CModelPart: m_tintAnim (+0x198, embedded CTintAnimator) and m_bHighlighted (+0x1B8, boolean highlight toggle). GetVisualOwner() returns a CVisualOwner* whose m_pRenderHandle resides at +0x1C8.
 * 
 * Algorithm: Checks m_bHighlighted; if non-zero, initiates a 0.1-second fade to pure red (1.0f, 0.0f, 0.0f) via m_tintAnim.SetColorFade(GetVisualOwner()->m_pRenderHandle, 1.0f, 0.0f, 0.0f, 0.1f). Otherwise initiates a 0.1-second fade back to neutral white (1.0f, 1.0f, 1.0f). In both paths finishes by invoking RefreshVisual().
 * 
 * Compiler codegen details: MSVC 7.1 tail-duplicates the epilogue pop esi and sibling tail-call jmp RefreshVisual() into both branches of the if/else statement and pushes all four float constants directly as immediate IEEE-754 32-bit bit patterns.
 */

struct CVisualOwner {
    int m_nPad0[114];
    void* m_pRenderHandle;
};

class CTintAnimator {
public:
    void SetColorFade(void* pHandle, float fR, float fG, float fB, float fDuration);
};

class CModelPart {
public:
    int m_nPad0[102];
    CTintAnimator m_tintAnim;
    int m_nPad19C[7];
    int m_bHighlighted;

    CVisualOwner* GetVisualOwner();
    void RefreshVisual();
    void UpdateHighlightTint();
};

void CModelPart::UpdateHighlightTint() {
    if (m_bHighlighted != 0) {
        CVisualOwner* pOwner = GetVisualOwner();
        m_tintAnim.SetColorFade(pOwner->m_pRenderHandle, 1.0f, 0.0f, 0.0f, 0.1f);
        RefreshVisual();
        return;
    }
    CVisualOwner* pOwner = GetVisualOwner();
    m_tintAnim.SetColorFade(pOwner->m_pRenderHandle, 1.0f, 1.0f, 1.0f, 0.1f);
    RefreshVisual();
}
