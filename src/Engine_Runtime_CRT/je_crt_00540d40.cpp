// Function: je_crt_00540d40
// Address:  0x00540d40 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:59:34.874Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540d40
/*
 * Notes:
 * Subsystem: Combat Style / Player Resource Requirement Check (`CCreature`, `CGameManager`, `CStyleCheckHelper`).
 * 
 * Role: `CStyleCheckHelper::HasInsufficientResources(int nStyleID)` (`__thiscall`, 1 stack parameter, `this` unused) checks whether the active player creature's truncated primary or secondary resource pools fall below the requirements for `nStyleID`, returning `1` if either is insufficient and `0` otherwise.
 * 
 * Parameters & Key Struct Offsets:
 * - `nStyleID` (`[esp+0x14]` after `push ecx; push ebx; push esi; push edi`, cached in `edi`): Style or ability identifier.
 * - `g_pApp` (`0x76c924`) -> `m_pGame` (`+0xa0`): `CGameManager::GetActivePlayer()` (`0x424700`).
 * - `CCreature` (`esi`):
 *   - `+0x478`: `float m_fStatPrimary` (compared against requirement type `1`).
 *   - `+0x48c`: `float m_fStatSecondary` (compared against requirement type `2`).
 *   - `GetStyleRequirement(int nStyleID, int nStatType, int nModifier)` (`0x4b7ea0`).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves `pPlayer = g_pApp->m_pGame->GetActivePlayer()`.
 * 2. Queries `nReqPrimary = pPlayer->GetStyleRequirement(nStyleID, 1, 0)` (`ebx`) and `nReqSecondary = pPlayer->GetStyleRequirement(nStyleID, 2, 0)` (`ecx`).
 * 3. Truncates `m_fStatSecondary` and `m_fStatPrimary` to `int` via inline x87 control-word rounding-to-zero (`fnstcw; or ah, 0xc; fldcw; fistp; fldcw`) and compares each against its requirement (`setl dl`, `setl al`).
 * 4. Combines both flags branchlessly via bitwise OR (`or eax, edx`) and returns the result.
 * 
 * Compiler Codegen Notes:
 * Using bitwise `|` with `bLowSecondary` evaluated before `bLowPrimary` generates zero conditional branches and reproduces MSVC 7.1 `/O2` inline x87 truncation, interleaved `pop edi`/`pop esi`/`pop ebx`, and dead parameter slot reuse for the saved FPU control word.
 */

struct CCreature {
    unsigned char m_pad00[0x478];
    float m_fStatPrimary;
    unsigned char m_pad47C[0x10];
    float m_fStatSecondary;

    int GetStyleRequirement(int nStyleID, int nStatType, int nModifier);
};

struct CGameManager {
    CCreature* GetActivePlayer();
};

struct CClientApp {
    unsigned char m_pad00[0xa0];
    CGameManager* m_pGame;
};

extern CClientApp* g_pApp;

class CStyleCheckHelper {
public:
    int HasInsufficientResources(int nStyleID);
};

int CStyleCheckHelper::HasInsufficientResources(int nStyleID) {
    CCreature* pPlayer = g_pApp->m_pGame->GetActivePlayer();
    int nReqPrimary = pPlayer->GetStyleRequirement(nStyleID, 1, 0);
    int nReqSecondary = pPlayer->GetStyleRequirement(nStyleID, 2, 0);
    int bLowSecondary = ((int)pPlayer->m_fStatSecondary < nReqSecondary);
    int bLowPrimary = ((int)pPlayer->m_fStatPrimary < nReqPrimary);
    return bLowPrimary | bLowSecondary;
}
