// Function: je_game_0049bb00
// Address:  0x0049bb00 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:08:36.729Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bb00
/*
 * Notes:
 * Subsystem: NWScript Built-in Command Handler (`CScriptCommands::ExecuteGetCreatureStatA`, BioWare_GameLogic.cpp).
 * Role: Implements an NWScript VM getter command that pops a creature object ID from the script stack, resolves the `CGameCreature*`, reads the integer stat/attribute field at `+0x780` (defaulting to `0` if the creature lookup fails), and pushes the result back onto the VM stack.
 * 
 * Parameters & Key Struct Offsets (`CScriptCommands*` in `ecx`, `ret 0x8`):
 * - `nCmd`, `nArgs` (`int`, `[esp+0x4]`, `[esp+0x8]`): standard NWScript command dispatch parameters (unused).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x9c` = `CScriptVM*` (`PopObjectId` at `0x694ca0`, `PushInt` at `0x694940`), `+0xa0` = `CWorldManager*` (`GetCreatureById` at `0x4611b0`).
 * - `CGameCreature`: `+0x780` = `int m_nStatValue`.
 * 
 * Algorithm & Return Codes:
 * Initializes `nObjId = 0xffffffff` and pops it via `PopObjectId(&nObjId)`, returning VM stack-underflow error `-100` (`0xffffff9c`) on failure. Wraps `nObjId` into a local `CObjectId` and calls `GetCreatureById(&id)`. If found, reads `pCreature->m_nStatValue`; otherwise keeps `0`. Pushes the integer via `PushInt(nResult)`, returning `0` on success or `-99` (`0xffffff9d`, stack overflow) via branchless `neg/sbb/and 0x63/add -99`. Exact twin of `0x49bb80` (which reads `+0x778`).
 */

struct CObjectId {
    unsigned int m_nId;
};

class CGameCreature {
public:
    unsigned char m_pad00[0x780];
    int m_nStatValue;                 // +0x780
};

class CScriptVM {
public:
    int PopObjectId(unsigned int* pOutId);
    int PushInt(int nValue);
};

class CWorldManager {
public:
    CGameCreature* GetCreatureById(const CObjectId* pId);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    CWorldManager* m_pWorld;          // +0xa0

    __forceinline CScriptVM* GetScriptVM() const { return m_pScriptVM; }
    __forceinline CWorldManager* GetWorld() const { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecuteGetCreatureStatA(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteGetCreatureStatA(int nCmd, int nArgs) {
    unsigned int nObjId = 0xffffffff;
    if (!g_pGameEngine->GetScriptVM()->PopObjectId(&nObjId)) {
        return -100;
    }
    CObjectId id;
    id.m_nId = nObjId;
    int nResult = 0;
    CGameCreature* pCreature = g_pGameEngine->GetWorld()->GetCreatureById(&id);
    if (pCreature != 0) {
        nResult = pCreature->m_nStatValue;
    }
    return g_pGameEngine->GetScriptVM()->PushInt(nResult) ? 0 : -99;
}
