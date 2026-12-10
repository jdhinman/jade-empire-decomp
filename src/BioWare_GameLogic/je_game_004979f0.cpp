// Function: je_game_004979f0
// Address:  0x004979f0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:01.785Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004979f0
/*
 * Notes:
 * Subsystem: NWScript Built-in Player Command Handler (`CScriptCommands::ExecutePlayerPairCommand`, BioWare_GameLogic.cpp).
 * Role: Pops two integer arguments from the NWScript VM stack, fetches the currently active player creature from the world manager, and passes both integers to `CGameCreature::ApplyScriptPair(int, int)` (`0x4f1890`).
 * 
 * Parameters & Key Struct Offsets (`CScriptCommands*` in `ecx`, `ret 0x8`):
 * - `nCmd`, `nArgs` (`int`, `[esp+0x4]`, `[esp+0x8]`): NWScript command dispatch arguments (unused).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x9c` = `CScriptVM*` (`PopInt` at `0x6948f0`), `+0xa0` = `CWorldManager*` (`GetActivePlayer` at `0x424700`).
 * 
 * Algorithm & Return Codes:
 * Zero-initializes `nArg1` and `nArg2`, caches `pVM = g_pGameEngine->m_pScriptVM`, and pops `nArg1` then `nArg2` via `PopInt`. Returns `-100` (`0xffffff9c`) if either stack pop fails. Otherwise calls `GetActivePlayer()` (`0x424700`) and, if non-null, invokes `pPlayer->ApplyScriptPair(nArg1, nArg2)` (`0x4f1890`) before returning `0`.
 */

class CGameCreature {
public:
    void ApplyScriptPair(int nArg1, int nArg2);
};

class CScriptVM {
public:
    int PopInt(int* pOutVal);
};

class CWorldManager {
public:
    CGameCreature* GetActivePlayer();
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    CWorldManager* m_pWorld;          // +0xa0

    __forceinline CScriptVM* GetScriptVM() { return m_pScriptVM; }
    __forceinline CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecutePlayerPairCommand(int nCmd, int nArgs);
};

int CScriptCommands::ExecutePlayerPairCommand(int nCmd, int nArgs) {
    int nArg1 = 0;
    int nArg2 = 0;
    CScriptVM* pVM = g_pGameEngine->GetScriptVM();
    if (!pVM->PopInt(&nArg1) || !pVM->PopInt(&nArg2)) {
        return -100;
    }
    CGameCreature* pPlayer = g_pGameEngine->GetWorld()->GetActivePlayer();
    if (pPlayer != 0) {
        pPlayer->ApplyScriptPair(nArg1, nArg2);
    }
    return 0;
}
