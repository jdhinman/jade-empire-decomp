// Function: je_ui_0051d5a0
// Address:  0x0051d5a0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:04.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d5a0
/*
 * Notes:
 * Subsystem: User Interface / Control Highlight & Effects (`CUiControlWidget::SetHighlightState`).
 * 
 * Role:
 * Updates the 1-bit highlight state flag (`bit 1` of the flags word at `+0x48`) on a UI control widget, refreshes its child visual if present, and lazily initializes or tears down two optional highlight effects (a polymorphic `CUiVirtualEffect` at `+0xc4` and a non-virtual `CUiMeshEffect` at `+0xcc`) based on their respective enable flags and the new highlight state.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `ESI`, `CUiControlWidget*`):
 *   - `+0x28`: `CUiChildVisual* m_pChildVisual` (`RefreshVisual` `0x51ce40`).
 *   - `+0x48`: bitfield word; bit `1` (`0x02`) is `m_bHighlight`.
 *   - `+0xc4`: `CUiVirtualEffect* m_pVirtualEffect` — polymorphic effect deleted via virtual deleting destructor (`vtable[0](1)`).
 *   - `+0xc8`: `int m_bUseVirtualEffect` — enables virtual effect when non-zero.
 *   - `+0xcc`: `CUiMeshEffect* m_pMeshEffect` — non-virtual effect deleted via `~CUiMeshEffect` (`0x459970`) + `operator delete` (`0x6b2306`).
 *   - `+0xd0`: `int m_bUseMeshEffect` — enables mesh effect when non-zero.
 * - `int bHighlight` (`[esp+0x4]`): new highlight state written into bit `1` of `+0x48`.
 * 
 * Algorithm & Side Effects:
 * 1. Updates bit `1` of `+0x48` via `this->m_bHighlight = bHighlight`.
 * 2. If `m_pChildVisual != 0`, invokes `m_pChildVisual->RefreshVisual()`.
 * 3. For the virtual effect: if `m_bUseVirtualEffect != 0 && m_bHighlight`, calls `InitVirtualEffect()` (`0x51bc90`); else if `m_bUseVirtualEffect == 0` and `m_pVirtualEffect != 0`, deletes and nulls `m_pVirtualEffect`.
 * 4. Repeats the same pattern for `m_bUseMeshEffect` / `m_pMeshEffect` (`InitMeshEffect` `0x51bcf0`).
 * 
 * Edge Cases & Codegen:
 * - Preserves existing effect instances when `m_bUse*Effect != 0` and `m_bHighlight == 0` without destroying them.
 * - Using an `unsigned int : 1` bitfield at bit 1 emits MSVC 7.1's exact `lea ecx, [eax+eax]; xor ecx, [esi+0x48]; and ecx, 2; xor [esi+0x48], ecx`, and matching virtual vs non-virtual destructors reproduces the exact 52-instruction layout.
 */

class CUiChildVisual {
public:
    void RefreshVisual();
};

class CUiVirtualEffect {
public:
    virtual ~CUiVirtualEffect();
};

class CUiMeshEffect {
public:
    ~CUiMeshEffect();
};

class CUiControlWidget {
public:
    unsigned char m_pad00[0x28];
    CUiChildVisual* m_pChildVisual;
    unsigned char m_pad2c[0x1c];
    unsigned int m_bFlag0 : 1;
    unsigned int m_bHighlight : 1;
    unsigned char m_pad4c[0x78];
    CUiVirtualEffect* m_pVirtualEffect;
    int m_bUseVirtualEffect;
    CUiMeshEffect* m_pMeshEffect;
    int m_bUseMeshEffect;

    void InitVirtualEffect();
    void InitMeshEffect();
    void SetHighlightState(int bHighlight);
};

void CUiControlWidget::SetHighlightState(int bHighlight) {
    this->m_bHighlight = bHighlight;

    if (this->m_pChildVisual != 0) {
        this->m_pChildVisual->RefreshVisual();
    }

    if (this->m_bUseVirtualEffect != 0 && this->m_bHighlight) {
        this->InitVirtualEffect();
    } else if (this->m_bUseVirtualEffect == 0) {
        if (this->m_pVirtualEffect != 0) {
            delete this->m_pVirtualEffect;
            this->m_pVirtualEffect = 0;
        }
    }

    if (this->m_bUseMeshEffect != 0 && this->m_bHighlight) {
        this->InitMeshEffect();
    } else if (this->m_bUseMeshEffect == 0) {
        if (this->m_pMeshEffect != 0) {
            delete this->m_pMeshEffect;
            this->m_pMeshEffect = 0;
        }
    }
}
