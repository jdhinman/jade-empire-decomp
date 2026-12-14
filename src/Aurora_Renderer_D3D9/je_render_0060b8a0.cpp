// Function: je_render_0060b8a0
// Address:  0x0060b8a0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:41:22.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b8a0
/*
 * Notes:
 * Subsystem & Role:
 * `CAuroraMaterialState::CAuroraMaterialState` is a `__thiscall` constructor in `Aurora_Renderer_D3D9.cpp` that initializes a 56-byte (`0x38`) rendering/material state block with an owner pointer, unit scale defaults (`1.0f`), and zeroed offset/flag fields.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`, returned in `EAX`): pointer to the `CAuroraMaterialState` instance being constructed.
 * - `pOwner` (`[esp+0x4]`): caller-provided owner/context pointer stored at offset `+0x0C`.
 * - Key initialized fields: `+0x00`, `+0x04`, `+0x08` (`0.0f`), `+0x0C` (`pOwner`), `+0x10` (`1.0f`), `+0x14` (`0.0f`), `+0x18` (`0.0f`), `+0x1C` (`0.0f`), `+0x20` (`1.0f`), `+0x24` (`0.0f`), `+0x2C` (`1.0f`), `+0x30` (`0.0f`), and `+0x34` (`0`). Field `+0x28` is intentionally left uninitialized by this constructor.
 * 
 * Algorithm & Side Effects:
 * The constructor saves `this` into `EAX` for the C++ constructor return convention, writes `pOwner` to `+0x0C`, and initializes the scalar/flag members to either `0` (`xor ecx, ecx`) or IEEE-754 `1.0f` (`0x3F800000` in `EDX`). No external calls or heap allocations occur.
 * 
 * Edge Cases & Codegen:
 * Callers must not read offset `+0x28` before explicitly assigning it elsewhere. Under MSVC 7.1 `/O2`, all floating-point constant stores (`0.0f` and `1.0f`) are lowered to integer register moves (`xor ecx, ecx` and `mov edx, 0x3f800000`) rather than x87 FPU instructions, eliminating stack frame setup and ending with `ret 4`.
 */

#include "je_common.h"

class CAuroraMaterialState {
public:
    float m_fParam00;
    float m_fParam04;
    float m_fParam08;
    void* m_pOwner;
    float m_fScaleX;
    float m_fOffsetX;
    float m_fBias18;
    float m_fBias1C;
    float m_fScaleY;
    float m_fOffsetY;
    uint32_t m_nReserved28;
    float m_fAlphaScale;
    float m_fFadeTimer;
    int32_t m_nFlags;

    CAuroraMaterialState(void* pOwner);
};

CAuroraMaterialState::CAuroraMaterialState(void* pOwner) {
    m_fParam04 = 0.0f;
    m_fParam08 = 0.0f;
    m_fParam00 = 0.0f;
    m_pOwner = pOwner;
    m_fScaleX = 1.0f;
    m_fOffsetX = 0.0f;
    m_fBias1C = 0.0f;
    m_fBias18 = 0.0f;
    m_fScaleY = 1.0f;
    m_fOffsetY = 0.0f;
    m_fFadeTimer = 0.0f;
    m_fAlphaScale = 1.0f;
    m_nFlags = 0;
}
