// Function: je_game_00687d50
// Address:  0x00687d50 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:41:34.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687d50
/*
 * Notes:
 * MiniGame projectile collision handler (`CMGProjectile::OnCollide`), located in the BioWare Aurora minigame object hierarchy adjacent to `CMGObjManager` in `BioWare_GameLogic.cpp`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CMGProjectile*`, with `m_pOwner` (`CMGObjectOwner*`) at `+0x10`, `m_pCollidedObject` (`CMGProjectile*`) at `+0xe0`, `m_nHitZone` (`int`) at `+0xe8`, and `m_pStats` (`CMGProjectileStats*`) at `+0xec`.
 * - `pOther` (`[esp+4]`): colliding `CMGProjectile*` (or minigame entity sharing the base `+0x10` `m_pOwner` slot).
 * - `nHitZone` (`[esp+8]`): integer hit-zone or collision-part index passed through to the owner callback.
 * - `CMGProjectileStats`: holds `float m_fDamage` at `+0x0c`.
 * 
 * Algorithm & Side Effects:
 * Unconditionally caches `pOther` in `m_pCollidedObject` and `nHitZone` in `m_nHitZone`. It then tests `m_pStats->m_fDamage != 0.0f`; if non-zero (or NaN), it dispatches `m_pOwner->OnProjectileImpact(pOther->m_pOwner, nHitZone, 0, 3)` through vtable offset `+0x94` (slot 37), notifying the owning minigame controller of impact event type `3` with flags `0`.
 * 
 * Edge Cases & Codegen:
 * Zero-damage projectiles still update collision bookkeeping fields without firing the owner callback; `m_pStats` is dereferenced unconditionally, and `m_pOwner` / `pOther` are dereferenced on the non-zero branch. Compiled as `__thiscall` (`ret 0x8`), saving `esi` for `nHitZone` and emitting x87 `fld 0.0f` / `fld [eax+0xc]` / `fucompp` / `fnstsw ax` / `test ah, 0x44` / `jnp` to skip the virtual dispatch when equal to zero.
 */

#include "je_common.h"

class CMGObjectOwner {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void OnProjectileImpact(CMGObjectOwner* pTargetOwner, int nHitZone, int nFlags, int nEventType) = 0;
};

struct CMGProjectileStats {
    unsigned char m_pad00[0x0c];
    float m_fDamage;
};

class CMGProjectile {
public:
    unsigned char m_pad00[0x10];
    CMGObjectOwner* m_pOwner;
    unsigned char m_pad14[0xcc];
    CMGProjectile* m_pCollidedObject;
    int m_nReserved;
    int m_nHitZone;
    CMGProjectileStats* m_pStats;

    void OnCollide(CMGProjectile* pOther, int nHitZone);
};

void CMGProjectile::OnCollide(CMGProjectile* pOther, int nHitZone) {
    m_pCollidedObject = pOther;
    m_nHitZone = nHitZone;
    if (m_pStats->m_fDamage != 0.0f) {
        m_pOwner->OnProjectileImpact(pOther->m_pOwner, nHitZone, 0, 3);
    }
}
