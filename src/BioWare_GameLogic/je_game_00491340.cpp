// Function: je_game_00491340
// Address:  0x00491340 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:16:03.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491340
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandResetActiveScreen is a BioWare NWScript VM command handler that queries the client GUI manager for screen ID -1 and invokes its virtual reset method before returning VM success code 0.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CNWVirtualMachineCommands*`, passed in ECX): script VM command dispatch object (unused by this handler).
 * - `nCommandId`, `nParameters` (`int`, `[esp + 0x04]`, `[esp + 0x08]`): standard NWScript command handler parameters (unused; cleaned via `ret 0x8`).
 * - Global `g_pAppManager` (`0x0076c924`, `CAppManager*`): application manager singleton.
 * - `CAppManager + 0xA0` (`CClientExoApp* m_pClientExoApp`): client application instance.
 * - `CClientExoApp + 0x124` (`CGuiManager* m_pGuiManager`): polymorphic GUI manager with vtable slot 36 (`+0x90`, `GetScreenById(int)`).
 * - `CGuiScreen` vtable slot 9 (`+0x24`, `ResetScreenState()`): invoked on the screen returned for ID `-1`.
 * 
 * Algorithm and side effects:
 * 1. Dereferences `g_pAppManager -> m_pClientExoApp -> m_pGuiManager` into `ecx`.
 * 2. Calls `m_pGuiManager->GetScreenById(-1)` (`push 0xffffffff; call DWORD PTR [edx + 0x90]`).
 * 3. Calls `ResetScreenState()` on the returned `CGuiScreen*` (`call DWORD PTR [edx + 0x24]`).
 * 4. Zeroes `eax` (`xor eax, eax`) and returns `0` (`ret 0x8`) to indicate successful VM command execution.
 * 
 * Edge cases and invariants:
 * - Assumes `g_pAppManager`, `m_pClientExoApp`, `m_pGuiManager`, and the `CGuiScreen*` returned for `-1` are all non-null when the script command runs.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` chains both virtual calls without allocating a stack frame or saving callee-saved registers, clearing `eax` via `xor eax, eax` immediately before `ret 0x8` (39 bytes, 11 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CGuiScreen {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void ResetScreenState();
};

class CGuiManager {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35();
    virtual CGuiScreen* GetScreenById(int nScreenId);
};

struct CClientExoApp {
    uint8_t m_pad000[0x124];
    CGuiManager* m_pGuiManager;
};

struct CAppManager {
    uint8_t m_pad000[0xA0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandResetActiveScreen(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandResetActiveScreen(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    g_pAppManager->m_pClientExoApp->m_pGuiManager->GetScreenById(-1)->ResetScreenState();
    return 0;
}
