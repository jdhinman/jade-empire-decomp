// Function: je_game_0048cca0
// Address:  0x0048cca0 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:36:45.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048cca0
/*
 * Notes:
 * Role and Subsystem:
 * CVirtualMachineCommands::ExecuteCommandFadeScreen (BioWare_GameLogic.cpp) is a NWScript virtual machine command handler that pops an RGB color triple, delay, duration, and integer flags from the VM stack, then allocates and starts two paired screen-fade effects (`CScreenColorEffect` type `0x66` and `CScreenAlphaEffect` type `0x19`).
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CVirtualMachineCommands*`) in ECX; `nCommandId` and `nParameters` on stack (`ret 0x8`, unused in handler body).
 * - `g_pGameApp->m_pVirtualMachine` (`+0x9c`): provides `StackPopFloat(float*)` and `StackPopInteger(int32_t*)`.
 * - `CScreenColorEffect`: size `0x44` (68 bytes), derives from `CScreenEffectBase` (`Start()`).
 * - `CScreenAlphaEffect`: size `0x2c` (44 bytes), derives from `CScreenEffectBase` (`Start()`).
 * 
 * Algorithm and Side Effects:
 * 1. Zero-initializes local `Vector3 vColor` and pops `vColor.x`, `vColor.y`, `vColor.z`, `fDelay`, `fDuration` (`StackPopFloat`), and `nFlags` (`StackPopInteger`). If any pop fails, returns `-100` (`0xffffff9c`).
 * 2. Allocates `pColorEffect = new CScreenColorEffect(0x66, &vColor, fDuration, nFlags)` and `pAlphaEffect = new CScreenAlphaEffect(0x19, fDelay, fDuration, nFlags)`.
 * 3. Calls `pColorEffect->Start()` and `pAlphaEffect->Start()`, then returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 2-state SEH frame (`sub esp, 0x1c`) protecting the two `operator new` allocations (states 0 and 1). Splitting all six `StackPop*` checks into separate `if` statements keeps the `-100` early return inline and reproduces all 105/105 instructions cleanly.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pOutInt);
    int32_t StackPopFloat(float* pOutFloat);
};

class CGameApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CGameApp* g_pGameApp;

class CScreenEffectBase {
public:
    void Start();
};

class CScreenColorEffect : public CScreenEffectBase {
public:
    unsigned char m_pad00[0x44];

    CScreenColorEffect(int32_t nType, const Vector3* pColor, float fDuration, int32_t nFlags);
};

class CScreenAlphaEffect : public CScreenEffectBase {
public:
    unsigned char m_pad00[0x2c];

    CScreenAlphaEffect(int32_t nType, float fDelay, float fDuration, int32_t nFlags);
};

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandFadeScreen(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandFadeScreen(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    Vector3 vColor;
    vColor.x = 0.0f;
    vColor.y = 0.0f;
    vColor.z = 0.0f;
    float fDelay;
    float fDuration;
    int32_t nFlags;

    if (!pVM->StackPopFloat(&vColor.x)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vColor.y)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&vColor.z)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fDelay)) {
        return -100;
    }
    if (!pVM->StackPopFloat(&fDuration)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFlags)) {
        return -100;
    }

    CScreenColorEffect* pColorEffect = new CScreenColorEffect(0x66, &vColor, fDuration, nFlags);
    CScreenAlphaEffect* pAlphaEffect = new CScreenAlphaEffect(0x19, fDelay, fDuration, nFlags);
    pColorEffect->Start();
    pAlphaEffect->Start();

    return 0;
}
