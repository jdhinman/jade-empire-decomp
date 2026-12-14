// Function: je_render_005f48d0
// Address:  0x005f48d0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:42:30.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f48d0
/*
 * Notes:
 * Predicate method (`CAuroraMaterial::HasValidSecondaryTexture`, `__thiscall` taking no stack arguments) that tests whether the secondary D3D9 texture slot (`m_pSecondaryTexture` at `+0x50`) holds an active, renderable texture. The adjacent methods at `0x005F4900` and `0x005F4910` operate on the primary texture slot at `+0x3C` using the same ref-counted `CAuroraTexture` interface (released via `0x00599690`), and renderer pass selection at `0x006296C0` calls this predicate.
 * 
 * Object layout and vtable slots:
 * - `this` (`ecx`): `CAuroraMaterial*` with `CAuroraTexture* m_pSecondaryTexture` at `+0x50`.
 * - `CAuroraTexture` vtable `+0x34` (slot 13): `bool IsPlaceholderOrUnloaded()` — returns `true` when the texture is a dummy/unloaded placeholder.
 * - `CAuroraTexture` vtable `+0x2C` (slot 11): `bool IsEmptyOrTransparent()` — returns `true` when the texture has no usable content or is flagged excluded.
 * 
 * Algorithm and edge cases:
 * 1. Checks `m_pSecondaryTexture != NULL`; if null, returns `false` (`xor al, al`).
 * 2. Invokes vtable slot 13 (`+0x34`); if it returns `true`, short-circuits and returns `false`.
 * 3. Invokes vtable slot 11 (`+0x2C`); if it returns `true`, returns `false`.
 * 4. Otherwise returns `true` (`mov al, 0x1`).
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) preserves `this` in `esi` across the two virtual calls and reloads `m_pSecondaryTexture` from `[esi+0x50]` before each virtual dispatch because indirect calls may alias member memory.
 * - Uses alternating scratch registers (`eax` for the first vtable pointer, `edx` for the second) and shares a single `xor al, al; pop esi; ret` false-return epilogue across all three short-circuit branches.
 */

#include "je_common.h"

class CAuroraTexture {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual bool IsEmptyOrTransparent();
    virtual void VSlot12();
    virtual bool IsPlaceholderOrUnloaded();
};

class CAuroraMaterial {
public:
    unsigned char m_pad00[0x50];
    CAuroraTexture* m_pSecondaryTexture;

    bool HasValidSecondaryTexture();
};

bool CAuroraMaterial::HasValidSecondaryTexture() {
    if (m_pSecondaryTexture != 0 &&
        !m_pSecondaryTexture->IsPlaceholderOrUnloaded() &&
        !m_pSecondaryTexture->IsEmptyOrTransparent()) {
        return true;
    }
    return false;
}
