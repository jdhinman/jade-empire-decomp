// Function: je_game_00493260
// Address:  0x00493260 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:10:28.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493260
/*
 * Notes:
 * Subsystem: NWScript Built-in GUI Command Handler (`CScriptCommands::ExecuteSetGuiScreenValue`, BioWare_GameLogic.cpp).
 * Role: Pops an integer argument from the NWScript VM stack and, if GUI screen `0x27` (`39`) is currently active, marks its embedded sub-control at `+0x2c4` visible (`m_nFlags |= 2` at `+0x2fc`) and stores the integer parameter into the screen's `+0x193c` field.
 * 
 * Parameters & Key Struct Offsets (`CScriptCommands*` in `ecx`, `ret 0x8`):
 * - `nCmd`, `nArgs` (`int`, `[esp+0x4]`, `[esp+0x8]`): NWScript command dispatch arguments (unused).
 * - Global `g_pGameEngine` (`0x76c924`): `+0x9c` = `CScriptVM*` (`PopInt` at `0x6948f0`), `+0xb4` = `CGuiManager*` (`GetScreen` at `0x55d9f0`).
 * - `CGuiScreen` (`ID 0x27`): `+0x2c4` = `CGuiSubControl m_subControl` (`+0x2fc` = `m_nFlags`, bit 1 set), `+0x193c` = `int m_nScriptValue`.
 * 
 * Algorithm & Return Codes:
 * Pops `nVal` via `PopInt(&nVal)`, returning `-100` (`0xffffff9c`) on underflow. Queries `GetScreen(0x27)` three times (existence check, visibility bit update on `+0x2fc`, and storing `nVal` to `+0x193c`), then returns `0`. Modders triggering HUD overlay updates from scripts can trace screen ID `0x27` and its `+0x193c` state slot here.
 */

class CGuiSubControl {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags;            // +0x38
};

class CGuiScreen {
public:
    unsigned char m_pad00[0x2c4];
    CGuiSubControl m_subControl;      // +0x2c4 (m_nFlags at +0x2fc)
    unsigned char m_pad300[0x163c];
    int m_nScriptValue;               // +0x193c
};

class CGuiManager {
public:
    CGuiScreen* GetScreen(int nScreenId);
};

class CScriptVM {
public:
    int PopInt(int* pOutVal);
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    unsigned char m_pada0[0x14];
    CGuiManager* m_pGuiManager;       // +0xb4

    __forceinline CScriptVM* GetScriptVM() const { return m_pScriptVM; }
    __forceinline CGuiManager* GetGuiManager() const { return m_pGuiManager; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecuteSetGuiScreenValue(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteSetGuiScreenValue(int nCmd, int nArgs) {
    int nVal;
    if (!g_pGameEngine->GetScriptVM()->PopInt(&nVal)) {
        return -100;
    }
    if (g_pGameEngine->GetGuiManager()->GetScreen(0x27) != 0) {
        CGuiSubControl* pCtrl = &g_pGameEngine->GetGuiManager()->GetScreen(0x27)->m_subControl;
        pCtrl->m_nFlags |= 2;
        g_pGameEngine->GetGuiManager()->GetScreen(0x27)->m_nScriptValue = nVal;
    }
    return 0;
}
