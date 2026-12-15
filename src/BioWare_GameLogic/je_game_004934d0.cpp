// Function: je_game_004934d0
// Address:  0x004934d0 (384 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:43:09.161Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004934d0
/*
 * Notes:
 * `CNWSVirtualMachineCommands::ExecuteCommandSetCreatureColors` (VA `0x004934d0`, 384 bytes, `BioWare_GameLogic.cpp`) implements a 7-argument NWScript virtual machine command that updates a creature's 6-float appearance/color parameter block and refreshes its visual representation.
 * 
 * ### Parameters & Stack Layout
 * - ABI: `__thiscall` (or `__stdcall` taking 2 unused command dispatch parameters `nCommandId`, `nParameters`, returning via `ret 0x8`).
 * - Pops 7 values from `g_pAppManager->m_pVirtualMachine` (`g_pAppManager` at `0x76c924`, `m_pVirtualMachine` at `+0x9C`):
 *   1. `unsigned int oidObject` via `StackPopObject` (`0x694ca0`)
 *   2. Six `float` parameters (`fVal0`–`fVal5`, zero-initialized to `0.0f` at `[esp+0x04]`..`[esp+0x18]`) via `StackPopFloat` (`0x694970`).
 * - If any `StackPop*` call fails, returns `-100` (`0xFFFFFF9C`, VM stack underflow error) immediately via an inline epilogue.
 * 
 * ### Object Resolution & Side Effects
 * 1. Wraps `oidObject` in a 4-byte `CObjectId` value object and resolves `CGameObject* pObj` through `g_pAppManager->m_pObjectArray->GetGameObject` (`m_pObjectArray` at `+0xA0`, callee `0x461950`).
 * 2. Guards execution on `pObj != nullptr`, `pObj->AsCreature() != nullptr` (vtable `+0x18`), and `!pObj->IsDestroyed()` (vtable `+0x28`).
 * 3. Copies `fVal0`–`fVal5` into a 24-byte `SCreatureColorParams` struct at `[esp+0x24..0x38]` and commits it to the creature via `CNWSCreature::SetColorParams` (`0x4b8130`, copying into creature offsets `+0x4FC..+0x510`).
 * 4. Invokes `pObj->AsCreature()->m_pVisuals->ApplyColorScheme(CObjectId(oidObject), CObjectId(0), 0)` (`m_pVisuals` at `CNWSCreature+0x620`, callee `0x436a60`), followed by `m_pVisuals->RebuildAppearance()` (`0x439880`).
 * 5. Always returns `0` (`VM_SUCCESS`) after argument popping succeeds, even when the target object is invalid, non-creature, or destroyed.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy`: `float` zero-initialization emits direct `mov DWORD PTR [esp+...], 0x0` stores without allocating a zero register; separate early-return `if` statements keep the `return -100` epilogue inline; a user-defined `CObjectId` copy constructor produces the `push ecx; mov eax, esp; mov DWORD PTR [eax], ...` in-place by-value argument construction sequence; and declaring `SCreatureColorParams params` in the outer block before `if` matches exact instruction scheduling of `mov [esp+0x34], ecx` before `lea eax, [esp+0x24]`.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
    CObjectId(const CObjectId& rOther) : m_nId(rOther.m_nId) {}
};

struct SCreatureColorParams {
    float m_fParam0;
    float m_fParam1;
    float m_fParam2;
    float m_fParam3;
    float m_fParam4;
    float m_fParam5;
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pValue);
    int StackPopObject(unsigned int* pObjectId);
};

class CCreatureVisuals {
public:
    void ApplyColorScheme(CObjectId oidTarget, CObjectId oidSource, int nFlags);
    void RebuildAppearance();
};

class CNWSCreature {
public:
    void SetColorParams(const SCreatureColorParams& rParams);

    unsigned char m_pad00[0x620];
    CCreatureVisuals* m_pVisuals;
};

class CGameObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual CNWSCreature* AsCreature() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual int IsDestroyed() = 0;
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectId& rObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandSetCreatureColors(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCreatureColors(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidObject;
    float fVal0 = 0.0f;
    float fVal1 = 0.0f;
    float fVal2 = 0.0f;
    float fVal3 = 0.0f;
    float fVal4 = 0.0f;
    float fVal5 = 0.0f;

    if (!pVM->StackPopObject(&oidObject)) return -100;
    if (!pVM->StackPopFloat(&fVal0)) return -100;
    if (!pVM->StackPopFloat(&fVal1)) return -100;
    if (!pVM->StackPopFloat(&fVal2)) return -100;
    if (!pVM->StackPopFloat(&fVal3)) return -100;
    if (!pVM->StackPopFloat(&fVal4)) return -100;
    if (!pVM->StackPopFloat(&fVal5)) return -100;

    SCreatureColorParams params;
    CObjectId oid(oidObject);
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetGameObject(oid);
    if (pObj && pObj->AsCreature() && !pObj->IsDestroyed()) {
        params.m_fParam0 = fVal0;
        params.m_fParam1 = fVal1;
        params.m_fParam2 = fVal2;
        params.m_fParam3 = fVal3;
        params.m_fParam4 = fVal4;
        params.m_fParam5 = fVal5;

        pObj->AsCreature()->SetColorParams(params);
        pObj->AsCreature()->m_pVisuals->ApplyColorScheme(CObjectId(oidObject), CObjectId(0), 0);
        pObj->AsCreature()->m_pVisuals->RebuildAppearance();
    }

    return 0;
}
