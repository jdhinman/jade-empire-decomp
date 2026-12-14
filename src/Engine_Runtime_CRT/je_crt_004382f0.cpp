// Function: je_crt_004382f0
// Address:  0x004382f0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:25.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004382f0
/*
 * Notes:
 * CGameEntity::ResetSubComponent (11 bytes) is a __thiscall forwarding thunk that delegates directly to `Reset()` on an embedded sub-component located at offset `+0x128` within `CGameEntity`.
 * 
 * Parameters and struct layout:
 * - `this` (`CGameEntity*` in `ecx`):
 *   - `+0x128`: `m_SubComponent` (`CEntitySubComponent`), an embedded member object.
 * 
 * Algorithm and side effects:
 * - Adjusts the `this` pointer (`ecx`) forward by `0x128` bytes (`add ecx, 0x128`) and tail-jumps (`jmp`) directly into `CEntitySubComponent::Reset()`. All side effects and return values are delegated to the target member function.
 * 
 * Edge cases and codegen details:
 * - MSVC 7.1 `/O2` performs sibling tail-call optimization, replacing `call` + `ret` with a single `add ecx, 0x128` followed by an unconditional relative `jmp`. Also matches compiler-generated multiple-inheritance `this`-adjustor thunks.
 */

struct CEntitySubComponent {
    void Reset();
};

struct CGameEntity {
    unsigned char m_pad00[0x128];
    CEntitySubComponent m_SubComponent;

    void ResetSubComponent();
};

void CGameEntity::ResetSubComponent() {
    m_SubComponent.Reset();
}
