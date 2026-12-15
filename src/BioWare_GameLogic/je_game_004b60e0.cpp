// Function: je_game_004b60e0
// Address:  0x004b60e0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:22:14.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b60e0
/*
 * Notes:
 * Constructor `CGameCombatController::CGameCombatController(void* pOwner)` in the BioWare game logic subsystem (`BioWare_GameLogic.cpp`). Initializes a 0x60-byte combat/action controller object owned by the caller-supplied entity pointer (`pOwner`).
 * 
 * Layout and initialization:
 * - Offsets +0x00..+0x37: Seven 8-byte `CExoStringField` subobjects (string pointer + buffer length), default-constructed to `{0, 0}` via inline member constructors before the constructor body executes.
 * - Offset +0x38: `m_pOwner` initialized from the single `__thiscall` stack parameter (`[esp+0x4]`).
 * - Offset +0x3C: `m_nTargetObjectId` initialized from the global invalid-object sentinel (`0x6e832c`, value `0xFFFFFFFF`).
 * - Offset +0x40: `m_nStateFlags = 0`.
 * - Offset +0x44, +0x4C: `m_nActiveStyleIndex = -1` and `m_nPendingStyleIndex = -1`.
 * - Offset +0x48: `m_nCombatMode = 6` (default idle/neutral mode constant).
 * - Offsets +0x50, +0x58, +0x5C: `m_nCooldownTicks`, `m_nEffectHandle`, and `m_nAnimationToken` zero-initialized; offset +0x54 is left uninitialized.
 * 
 * Compiler codegen details:
 * - Because this is a C++ constructor, MSVC 7.1 copies `this` from `ecx` to `eax` (`mov eax, ecx`) so `this` is returned in `eax`, freeing `ecx` for `xor ecx, ecx` zero stores.
 * - Declaring the seven 8-byte string subobjects with inline default constructors causes MSVC 7.1 to emit the 14 zero-stores in strict offset order (+0x00..+0x34) before scheduling `mov [eax+0x38], edx`, matching the exact instruction schedule (29 instructions, `ret 0x4`, no SEH).
 */

extern unsigned int g_nInvalidObjectId;

struct CExoStringField {
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoStringField() : m_sString(0), m_nBufferLength(0) {}
};

class CGameCombatController {
public:
    CExoStringField m_sPrimaryActionTag;    // +0x00..+0x07
    CExoStringField m_sSecondaryActionTag;  // +0x08..+0x0F
    CExoStringField m_sStyleName;           // +0x10..+0x17
    CExoStringField m_sHitReactionTag;      // +0x18..+0x1F
    CExoStringField m_sBlockReactionTag;    // +0x20..+0x27
    CExoStringField m_sSoundEventTag;       // +0x28..+0x2F
    CExoStringField m_sEffectTag;           // +0x30..+0x37
    void* m_pOwner;                         // +0x38
    unsigned int m_nTargetObjectId;         // +0x3C
    int m_nStateFlags;                      // +0x40
    int m_nActiveStyleIndex;                // +0x44
    int m_nCombatMode;                      // +0x48
    int m_nPendingStyleIndex;               // +0x4C
    int m_nCooldownTicks;                   // +0x50
    int m_nReservedPad;                     // +0x54
    int m_nEffectHandle;                    // +0x58
    int m_nAnimationToken;                  // +0x5C

    CGameCombatController(void* pOwner);
};

CGameCombatController::CGameCombatController(void* pOwner) {
    m_pOwner = pOwner;
    m_nTargetObjectId = g_nInvalidObjectId;
    m_nStateFlags = 0;
    m_nActiveStyleIndex = -1;
    m_nCombatMode = 6;
    m_nPendingStyleIndex = -1;
    m_nCooldownTicks = 0;
    m_nEffectHandle = 0;
    m_nAnimationToken = 0;
}
