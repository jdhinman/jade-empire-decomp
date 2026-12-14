// Function: je_game_0047fe60
// Address:  0x0047fe60 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:36:51.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047fe60
/*
 * Notes:
 * Subsystem: NWScript Virtual Machine / Effect Creation Commands (`CNWVirtualMachineCommands::ExecuteCommandEffectType37`).
 * 
 * Role:
 * Implements a single-parameter NWScript effect constructor command for effect type `37` (`0x25`). Pops an integer parameter from the script VM stack, allocates and initializes a `CGameEffect` instance of type `0x25` stamped with the currently executing script object as its creator, pushes a copy onto the VM stack as engine structure type `0` (`EFFECT`), and frees the temporary `CGameEffect`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `EDI`, `CNWVirtualMachineCommands*`):
 *   - `+0x08`: `ObjectId m_hCurrentObject` — creator object ID stamped onto the effect.
 * - `int nCommandId`, `int nParameters` (`ret 0x8`): standard NWScript command handler signature (unused).
 * - Global `g_pClientExoApp` (`0x76c924`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (`StackPopInteger` `0x6948f0`, `StackPushEngineStructure` `0x694c40`).
 *   - `+0xa0`: `CClientExoAppInternal* m_pInternal` (`CreateEffect` `0x424c30`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_pVirtualMachine->StackPopInteger(&nParam)`; returns VM error `-100` (`0xffffff9c`) on underflow/type mismatch.
 * 2. Allocates a `CGameEffect` via `m_pInternal->CreateEffect(0x25, nParam)` and binds `this->m_hCurrentObject` via `SetCreator` (`0x50fe80`).
 * 3. Pushes the effect onto the VM stack via `StackPushEngineStructure(0, pEffect)`; records `-99` (`0xffffff9d`) if the push fails, otherwise `0`.
 * 4. Destroys and deletes `pEffect` (`~CGameEffect` `0x50f7d0` + `operator delete` `0x6b2306`) if non-null, and returns the status code.
 * 
 * Edge Cases & Codegen:
 * - Always deletes `pEffect` even when `StackPushEngineStructure` fails, preventing leaks.
 * - Caching `pVM`, `pInternal`, and `pVM2` in local pointers matches MSVC 7.1's exact scratch-register round-robin phase (`eax`/`edx`/`ecx`) across all three global app dereferences.
 */

struct ObjectId {
    unsigned int m_nId;
};

class CGameEffect {
public:
    ~CGameEffect();
    void SetCreator(const ObjectId& rCreator);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
    int StackPushEngineStructure(int nStructType, void* pValue);
};

class CClientExoAppInternal {
public:
    CGameEffect* CreateEffect(int nEffectType, int nParam);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    ObjectId m_hCurrentObject;

    int ExecuteCommandEffectType37(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandEffectType37(int nCommandId, int nParameters) {
    int nParam = 0;
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nParam)) {
        return -100;
    }

    CClientExoAppInternal* pInternal = g_pClientExoApp->m_pInternal;
    CGameEffect* pEffect = pInternal->CreateEffect(0x25, nParam);
    ObjectId hCreator = this->m_hCurrentObject;
    pEffect->SetCreator(hCreator);

    int nResult = 0;
    CVirtualMachine* pVM2 = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM2->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }

    if (pEffect != 0) {
        delete pEffect;
    }
    return nResult;
}
