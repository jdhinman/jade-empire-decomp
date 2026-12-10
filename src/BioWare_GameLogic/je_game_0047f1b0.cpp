// Function: je_game_0047f1b0
// Address:  0x0047f1b0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:18:38.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f1b0
/*
 * Notes:
 * Subsystem: NWScript Built-in Creature Command Handler (`CScriptCommands::ExecuteSetCreatureParam`, BioWare_GameLogic.cpp).
 * Role: Pops an object ID and an integer parameter from the NWScript VM stack, resolves the target `CGameCreature*` via the world manager, and invokes `CGameCreature::SetScriptParam(int)` (`0x4b80a0`) when the creature exists.
 * 
 * Parameters & Key Struct Offsets (`CScriptCommands*` in `ecx`, `ret 0x8`):
 * - `nCmd`, `nArgs` (`int`, `[esp+0x4]`, `[esp+0x8]`): NWScript command dispatch arguments (unused).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x9c` = `CScriptVM*` (`PopObjectId` at `0x694ca0`, `PopInt` at `0x6948f0`), `+0xa0` = `CWorldManager*` (`GetCreatureById` at `0x4611b0`).
 * 
 * Algorithm & Return Codes:
 * Caches `pVM = g_pGameEngine->m_pScriptVM`, initializes `nObjId = 0`, and pops `nObjId` then `nParam`. If either pop fails, returns `-100` (`0xffffff9c`). Otherwise copies `nObjId` into a local `CObjectId` and calls `GetCreatureById(&id)`; if a non-null `CGameCreature*` is returned, forwards `nParam` to `0x4b80a0`. Always returns `0` after the pops succeed, even if the object ID does not resolve to a live creature.
 */

struct CObjectId {
    unsigned int m_nId;
};

class CGameCreature {
public:
    void SetScriptParam(int nParam);
};

class CScriptVM {
public:
    int PopObjectId(unsigned int* pOutId);
    int PopInt(int* pOutVal);
};

class CWorldManager {
public:
    CGameCreature* GetCreatureByObjectId(const CObjectId* pId);
    __forceinline CGameCreature* GetCreatureById(unsigned int nObjId) {
        CObjectId id;
        id.m_nId = nObjId;
        return GetCreatureByObjectId(&id);
    }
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
    int ExecuteSetCreatureParam(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteSetCreatureParam(int nCmd, int nArgs) {
    CScriptVM* pVM = g_pGameEngine->GetScriptVM();
    unsigned int nObjId;
    int nParam = 0;
    if (!pVM->PopObjectId(&nObjId)) {
        return -100;
    }
    if (!pVM->PopInt(&nParam)) {
        return -100;
    }
    CGameCreature* pCreature = g_pGameEngine->GetWorld()->GetCreatureById(nObjId);
    if (pCreature != 0) {
        pCreature->SetScriptParam(nParam);
    }
    return 0;
}
