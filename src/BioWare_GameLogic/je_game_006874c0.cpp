// Function: je_game_006874c0
// Address:  0x006874c0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:49:48.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006874c0
/*
 * Notes:
 * Constructs a `CGameProjectileEntity`, invoking its core base constructor, running intermediate base field zeroing, installing the derived vtable, default-constructing four embedded 3D vector members, and zeroing flight state scalars.
 * 
 * Subsystem & Role:
 * Part of the gameplay projectile/entity hierarchy (`CGameProjectileEntity::CGameProjectileEntity`, paired with `InitializeProjectile` at `0x00687590`). Prepares a clean zero-initialized projectile instance prior to spawn configuration.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGameProjectileEntity*` (0x130+ bytes):
 *   - `+0x00`: vtable pointer (`0x7140e4`), base constructor `CGameEntityCore::CGameEntityCore()` at `0x686240`
 *   - `+0xd4..+0xf0`: intermediate base class fields (`+0xd4..+0xe0`, `+0xec`, `+0xf0` DWORDs and `+0xe4` byte) zeroed before the derived vtable store
 *   - `+0xf4`, `+0xf8`, `+0x120`: integer state flags (`m_nFlightState`, `m_nSubState`, `m_nExtraFlag`)
 *   - `+0xfc..+0x11c` and `+0x124..+0x12c`: four 12-byte `SGameVec3` members (`m_vFlightParams`, `m_vTargetPosition`, `m_vOriginPosition`, `m_vVelocity`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `CGameEntityCore::CGameEntityCore()` (`0x686240`).
 * 2. Zeroes intermediate base fields (`+0xd4..+0xf0`), then writes the derived vtable pointer to `[this]`.
 * 3. Default-constructs the four `SGameVec3` members to `(0, 0, 0)`, then explicitly re-zeroes `m_vFlightParams` and `m_vTargetPosition` plus `m_nFlightState`, `m_nSubState`, and `m_nExtraFlag` in the constructor body. Returns `this`.
 * 
 * Edge Cases & Invariants:
 * - Straight-line constructor with zero branches.
 * 
 * Compiler Codegen:
 * MSVC 7.1 keeps `0` in `eax` across all 28 zero stores after `CGameEntityCore::CGameEntityCore()`, preserves the redundant zeroing of `+0xfc..+0x110` from member default-construction plus body assignment, and returns `this` in `eax`.
 */

struct SGameVec3 {
    float x;
    float y;
    float z;

    SGameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CGameEntityCore {
public:
    virtual void V00();
    unsigned char m_pad04[0xd0];

    CGameEntityCore();
};

class CGameEntityIntermediate : public CGameEntityCore {
public:
    int m_nFieldD4;
    int m_nFieldD8;
    int m_nFieldDC;
    int m_nFieldE0;
    unsigned char m_bFlagE4;
    unsigned char m_padE5[3];
    int m_nFieldE8;
    int m_nFieldEC;
    int m_nFieldF0;

    CGameEntityIntermediate() {
        m_nFieldD4 = 0;
        m_nFieldD8 = 0;
        m_nFieldDC = 0;
        m_nFieldE0 = 0;
        m_nFieldEC = 0;
        m_nFieldF0 = 0;
        m_bFlagE4 = 0;
    }
};

class CGameProjectileEntity : public CGameEntityIntermediate {
public:
    virtual void V00();

    int m_nFlightState;
    int m_nSubState;
    SGameVec3 m_vFlightParams;
    SGameVec3 m_vTargetPosition;
    SGameVec3 m_vOriginPosition;
    int m_nExtraFlag;
    SGameVec3 m_vVelocity;

    CGameProjectileEntity();
};

CGameProjectileEntity::CGameProjectileEntity()
    : m_vFlightParams(), m_vTargetPosition(), m_vOriginPosition(), m_vVelocity() {
    m_vFlightParams.x = 0.0f;
    m_vFlightParams.y = 0.0f;
    m_vFlightParams.z = 0.0f;
    m_vTargetPosition.x = 0.0f;
    m_vTargetPosition.y = 0.0f;
    m_vTargetPosition.z = 0.0f;
    m_nFlightState = 0;
    m_nSubState = 0;
    m_nExtraFlag = 0;
}
