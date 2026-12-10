// Function: je_game_0048a9a0
// Address:  0x0048a9a0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:56:33.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048a9a0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's Aurora Engine script command implementer (`CVirtualMachineCmdImplementer` in `BioWare_GameLogic.cpp`). Handles a two-parameter scripting command (`ret 0x8`, standard `(int nCommandId, int nParameters)` ABI) that reads the current pair of area visual/effect float values, pops a replacement second float from the NWScript virtual machine stack, and writes the updated pair back to the active area effect controller.
 * 
 * Parameters & Key Struct Offsets:
 * - `g_pAppManager` (`0x76c924`): global engine manager holding `m_pVirtualMachine` at `+0x9c` and `m_pClientExoApp` at `+0xa0`.
 * - `CClientExoAppInternal::GetAreaVisualState()` (`0x4246d0`): returns the active area visual state object, which stores `m_pEffectTarget` at `+0x1c8`.
 * - `CScriptEffectTarget` virtual interface: slot `+0x38` (`GetFloatPair(float*, float*)`) retrieves both current floats, and slot `+0x3c` (`SetFloatPair(float, float)`) applies the updated pair.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `g_pAppManager->m_pVirtualMachine` and invokes `GetFloatPair(&fFirst, &fSecond)` on the active area effect target.
 * 2. Pops the new second float via `CVirtualMachine::StackPopFloat(&fSecond)` (`0x694970`). On stack underflow/type failure, returns `-100` (`0xffffff9c`, standard VM stack error code) without mutating the effect target.
 * 3. Re-fetches the area effect target from `g_pAppManager` and calls `SetFloatPair(fFirst, fSecond)`, preserving `fFirst` while applying the script-supplied `fSecond`, then returns `0` (success).
 * 
 * Modding & Codegen Notes:
 * Hooking virtual slot `+0x3c` on the area effect target lets mods clamp or dynamically override scripted area visual parameters. MSVC 7.1 allocates both floats on an 8-byte stack frame (`sub esp, 8`), passes their addresses in reverse argument order, and preserves `pVM` in `esi` across the initial getter call.
 */

class CScriptEffectTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void GetFloatPair(float* pfFirst, float* pfSecond);
    virtual void SetFloatPair(float fFirst, float fSecond);
};

class CAreaVisualState {
public:
    unsigned char m_pad00[0x1C8];
    CScriptEffectTarget* m_pEffectTarget;
    CScriptEffectTarget* GetEffectTarget() { return m_pEffectTarget; }
};

class CClientExoAppInternal {
public:
    CAreaVisualState* GetAreaVisualState();
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pfValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetAreaEffectValue(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetAreaEffectValue(int nCommandId, int nParameters) {
    float fSecond;
    float fFirst;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    g_pAppManager->m_pClientExoApp->GetAreaVisualState()->GetEffectTarget()->GetFloatPair(&fFirst, &fSecond);
    if (!pVM->StackPopFloat(&fSecond)) {
        return -100;
    }
    g_pAppManager->m_pClientExoApp->GetAreaVisualState()->GetEffectTarget()->SetFloatPair(fFirst, fSecond);
    return 0;
}
