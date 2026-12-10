// Function: je_game_0048a830
// Address:  0x0048a830 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:23:20.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a830
/*
 * Notes:
 * Subsystem: NWScript Built-in Area Environment Command (`CScriptCommands::ExecuteSetAreaFogStart`, BioWare_GameLogic.cpp).
 * Role: Reads the current two-float fog/environment parameter pair from the active area's environment controller, pops a replacement value for the first float from the NWScript VM stack, and writes the updated `(fValA, fValB)` pair back to the area environment.
 * 
 * Parameters & Key Struct Offsets (`CScriptCommands*` in `ecx`, `ret 0x8`):
 * - `nCmd`, `nArgs` (`int`, `[esp+0x4]`, `[esp+0x8]`): NWScript command dispatch arguments (unused).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x9c` = `CScriptVM*` (`PopFloat` at `0x694970`), `+0xa0` = `CWorldManager*` (`GetActiveArea` at `0x4246d0`).
 * - `CWorldArea`: `+0x1c8` = `CAreaEnvironment* m_pEnvironment` (vtable `+0x38` = `GetFogParams(float*, float*)`, `+0x3c` = `SetFogParams(float, float)`).
 * 
 * Algorithm & Return Codes:
 * Fetches `(fValA, fValB)` from `GetActiveArea()->m_pEnvironment->GetFogParams(&fValA, &fValB)`, then pops a new `fValA` via `PopFloat(&fValA)`. Returns `-100` (`0xffffff9c`) on VM stack underflow; otherwise updates the active area's environment via `SetFogParams(fValA, fValB)` and returns `0`.
 */

class CAreaEnvironment {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34();
    virtual void GetFogParams(float* pOutA, float* pOutB); // +0x38
    virtual void SetFogParams(float fValA, float fValB);   // +0x3c
};

class CWorldArea {
public:
    unsigned char m_pad00[0x1c8];
    CAreaEnvironment* m_pEnvironment; // +0x1c8

    CAreaEnvironment* GetEnvironment() { return m_pEnvironment; }
};

class CScriptVM {
public:
    int PopFloat(float* pOutVal);
};

class CWorldManager {
public:
    CWorldArea* GetActiveArea();
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    CWorldManager* m_pWorld;          // +0xa0

    CScriptVM* GetScriptVM() { return m_pScriptVM; }
    CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecuteSetAreaFogStart(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteSetAreaFogStart(int nCmd, int nArgs) {
    CScriptVM* pVM = g_pGameEngine->GetScriptVM();
    float fValA, fValB;
    g_pGameEngine->GetWorld()->GetActiveArea()->GetEnvironment()->GetFogParams(&fValA, &fValB);
    if (!pVM->PopFloat(&fValA)) {
        return -100;
    }
    g_pGameEngine->GetWorld()->GetActiveArea()->GetEnvironment()->SetFogParams(fValA, fValB);
    return 0;
}
