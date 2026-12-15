// Function: je_game_004693b0
// Address:  0x004693b0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:47:01.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004693b0
/*
 * Notes:
 * Constructor for `CSWActionTarget` (`CSWActionTarget::CSWActionTarget(uint32_t nType, uint32_t nSubType)`), a BioWare Aurora Engine action/target descriptor struct in `BioWare_GameLogic.cpp`.
 * 
 * Role and Subsystem:
 * `CSWActionTarget` encapsulates a typed action or event target reference, pairing a 4-bit masked type tag and subtype identifier with an optional target object ID (`OBJECT_INVALID` by default), a 3D world position vector (`CVector`), and auxiliary parameter/flag fields.
 * 
 * Object Layout and Field Offsets:
 * - `0x00`: `uint32_t m_nType` (initialized to `nType & 0xF`)
 * - `0x04`: `uint32_t m_nSubType` (initialized to `nSubType`)
 * - `0x08`: `uint32_t m_nParam0` (initialized to `0`)
 * - `0x0C`: `uint32_t m_nParam1` (initialized to `0`)
 * - `0x10`: `uint32_t m_oidTarget` (initialized to `0xFFFFFFFF` / `OBJECT_INVALID`)
 * - `0x14`..`0x1F`: `CVector m_vPosition` (`float x, y, z`; default-constructed to `(0.0f, 0.0f, 0.0f)` and reassigned `CVector(0.0f, 0.0f, 0.0f)` in the constructor body)
 * - `0x20`: `uint32_t m_nFlags` (initialized to `0`)
 * 
 * Algorithm and Edge Cases:
 * 1. Default-constructs the embedded `CVector m_vPosition` member, zeroing `+0x14`, `+0x18`, and `+0x1C`.
 * 2. Masks `nType` with `0xF` to constrain the type field to its valid 4-bit range and stores `nSubType` verbatim.
 * 3. Initializes `m_oidTarget` to `0xFFFFFFFF` (`OBJECT_INVALID`), clears `m_nParam0`, `m_nParam1`, and `m_nFlags` to `0`, and assigns `m_vPosition = CVector(0.0f, 0.0f, 0.0f)`.
 * 4. Returns `this` in `EAX` and cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2`) allocates a 12-byte stack temporary (`sub esp, 0xC`) for the `CVector(0.0f, 0.0f, 0.0f)` rvalue assigned to `m_vPosition`. Copy-propagation forwards the zeroed register (`ecx`) directly into `m_vPosition` (`+0x14`, `+0x18`, `+0x1C`) while retaining the three stack writes to `[esp]`, `[esp+4]`, and `[esp+8]`, and hoists `m_vPosition`'s `.x` and `.y` stores before `m_oidTarget = 0xFFFFFFFF`.
 */

struct CVector {
    float x, y, z;
    CVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
    CVector(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
};

class CSWActionTarget {
public:
    uint32_t m_nType;
    uint32_t m_nSubType;
    uint32_t m_nParam0;
    uint32_t m_nParam1;
    uint32_t m_oidTarget;
    CVector m_vPosition;
    uint32_t m_nFlags;

    CSWActionTarget(uint32_t nType, uint32_t nSubType);
};

CSWActionTarget::CSWActionTarget(uint32_t nType, uint32_t nSubType) {
    m_nType = nType & 0xf;
    m_nSubType = nSubType;
    m_oidTarget = 0xffffffff;
    m_nParam0 = 0;
    m_nParam1 = 0;
    m_nFlags = 0;
    m_vPosition = CVector(0.0f, 0.0f, 0.0f);
}
