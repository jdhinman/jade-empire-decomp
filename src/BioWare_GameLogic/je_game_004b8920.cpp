// Function: je_game_004b8920
// Address:  0x004b8920 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:03:08.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8920
/*
 * Notes:
 * Subsystem / Role:
 * Player-identity predicate (`CGameObject::IsControlledByPlayer`) in `BioWare_GameLogic.cpp`. Checks whether the current game object's `CObjectId` matches the object ID of the active player creature obtained from `g_pClientExoApp->m_pGameWorld`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`, 0 stack args): pointer to `CGameObject`:
 *   - `+0x08`: `CObjectId m_oidSelf` — 32-bit object identifier wrapper (`unsigned int m_nId`).
 * - Global `g_pClientExoApp` (`0x0076c924`): singleton pointer to `CClientExoApp`:
 *   - `+0xa0`: `CGameWorld* m_pGameWorld` — game world/module subsystem providing `GetPlayerCreature()`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_pClientExoApp->m_pGameWorld->GetPlayerCreature()` (`0x00424700`).
 * 2. Initializes `bResult = 0`.
 * 3. If `pPlayer != NULL`, invokes `pPlayer->GetObjectId()` (`0x004e7240`, returning `CObjectId` via a 4-byte stack temporary) and compares the returned ID against `m_oidSelf`.
 * 4. Sets `bResult = 1` on match and returns `bResult` (`0` or `1`) in `EAX` with no state modifications.
 * 
 * Edge Cases & Codegen Notes:
 * - Safely returns `0` when `GetPlayerCreature()` returns `NULL`; assumes `g_pClientExoApp` and `m_pGameWorld` are non-null.
 * - Declaring `int bResult = 0` after `GetPlayerCreature()` causes MSVC 7.1 `/O2` to allocate `bResult` in `EDI` and emit `xor edi, edi` immediately after `call GetPlayerCreature`, matching the exact 23-instruction schedule and `push ecx` / `pop ecx` 4-byte stack temporary slot.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    bool operator==(const CObjectId& other) const {
        return m_nId == other.m_nId;
    }
};

class CGameCreature {
public:
    CObjectId GetObjectId();
};

class CGameWorld {
public:
    CGameCreature* GetPlayerCreature();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CClientExoApp* g_pClientExoApp;

class CGameObject {
public:
    unsigned char m_pad00[8];
    CObjectId m_oidSelf;

    int IsControlledByPlayer();
};

int CGameObject::IsControlledByPlayer() {
    CGameCreature* pPlayer = g_pClientExoApp->m_pGameWorld->GetPlayerCreature();
    int bResult = 0;
    if (pPlayer != 0) {
        if (pPlayer->GetObjectId() == m_oidSelf) {
            bResult = 1;
        }
    }
    return bResult;
}
