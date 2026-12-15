// Function: je_game_004946c0
// Address:  0x004946c0 (435 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:56:52.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004946c0
/*
 * Notes:
 * `CNWSVirtualMachineCommands::ExecuteCommandSetObjectActive` (VA `0x004946c0`, 435 bytes, `BioWare_GameLogic.cpp`) implements a variadic (2, 4, or 6 parameter) NWScript virtual machine command that activates or deactivates a game object in the world, optionally setting creature fade-in/fade-out durations and triggering a spawn visual effect.
 * 
 * ### Parameters & Stack Layout
 * - ABI: `__thiscall` (`nCommandId` at `[esp+0x24]`, `nParameters` at `[esp+0x28]`, `ret 0x8`, 24-byte local frame).
 * - Pops arguments from `g_pAppManager->m_pVirtualMachine` (`g_pAppManager` at `0x76c924`, `+0x9C`):
 *   1. `oidObject` via `StackPopObject` (`0x694ca0`) and `bEnable` via `StackPopInteger` (`0x6948f0`).
 *   2. If `nParameters >= 4`: pops `nFadeInMs` and `nFadeOutMs` (default `37` = `0x25` each).
 *   3. If `nParameters == 6`: pops `nEffectId` and `nEffectParam` (default `-1` each).
 * - Any pop failure returns `-100` (`0xFFFFFF9C`, VM stack underflow) via an inline early epilogue.
 * 
 * ### Object Resolution & Side Effects
 * 1. Resolves `CGameObject* pObj` via `g_pAppManager->GetObjectArray()->GetGameObject(CObjectId(oidObject))` (`+0xA0`, callee `0x461950`). Ignores null or destroyed objects (`IsDestroyed()`, vtable `+0x28`).
 * 2. When `bEnable != 0` and `!pObj->IsSuspended()` (vtable `+0x94`):
 *    - For creatures (`AsCreature()`, vtable `+0x18`), stores positive `nFadeInMs` into `CNWSCreature+0x738` (`short`) and positive `nFadeOutMs` into `CNWSCreature+0x73A` (`short`).
 *    - Calls `pObj->ActivateInWorld()` (vtable `+0xAC`).
 *    - If `nEffectId > 0`, calls `PlaySpawnVisualEffect(nEffectId, pObj->m_oidSelf, 0, nEffectParam, 1, 0, 1)` (`0x504c20`, `__cdecl`, passing `pObj->m_oidSelf` from `+0x08` by value) and returns `0`.
 * 3. When `bEnable == 0` and `pObj->IsActiveInWorld()` (vtable `+0x90`):
 *    - For creatures, stores positive `nFadeOutMs` into `CNWSCreature+0x73A`.
 *    - Calls `pObj->DeactivateInWorld(0)` (vtable `+0xB0`).
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy`: `CObjectId`'s copy constructor includes a self-assignment guard (`if (this != &rOther)`), producing the inline `cmp ecx, eax; je` sequence when passing `pObj->m_oidSelf` by value; inline `SetFadeIn`/`SetFadeOut` setters keep `nFadeInMs`/`nFadeOutMs` in `edi` across virtual `AsCreature()` calls; and `GetObjectArray()` preserves the exact `edx`/`eax` scratch register phase.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopObject(unsigned int* pObjectId);
};

class CNWSCreature {
public:
    void SetFadeIn(short wVal) { m_wFadeInDuration = wVal; }
    void SetFadeOut(short wVal) { m_wFadeOutDuration = wVal; }

    unsigned char m_pad00[0x738];
    short m_wFadeInDuration;
    short m_wFadeOutDuration;
};

class CGameObject {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual CNWSCreature* AsCreature() = 0; // +0x18
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual int IsDestroyed() = 0;          // +0x28
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual int IsActiveInWorld() = 0;      // +0x90
    virtual int IsSuspended() = 0;          // +0x94
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void ActivateInWorld() = 0;     // +0xac
    virtual void DeactivateInWorld(int nFlag) = 0; // +0xb0

    unsigned char m_pad04[0x04];
    CObjectId m_oidSelf;                    // +0x08
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectId& rObjectId);
};

class CAppManager {
public:
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }

    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

extern "C" void PlaySpawnVisualEffect(int nEffectId, CObjectId oidTarget, int nParam2, int nEffectParam, int nFlag1, int nFlag2, int nFlag3);

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandSetObjectActive(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetObjectActive(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int bEnable;
    unsigned int oidObject;
    int nEffectParam;
    int nFadeInMs = 37;
    int nFadeOutMs = 37;
    int nEffectId = -1;
    nEffectParam = -1;

    if (!pVM->StackPopObject(&oidObject)) return -100;
    if (!pVM->StackPopInteger(&bEnable)) return -100;

    if (nParameters >= 4) {
        if (!pVM->StackPopInteger(&nFadeInMs)) return -100;
        if (!pVM->StackPopInteger(&nFadeOutMs)) return -100;
    }

    if (nParameters == 6) {
        if (!pVM->StackPopInteger(&nEffectId)) return -100;
        if (!pVM->StackPopInteger(&nEffectParam)) return -100;
    }

    CGameObject* pObj = g_pAppManager->GetObjectArray()->GetGameObject(CObjectId(oidObject));
    if (pObj && !pObj->IsDestroyed()) {
        if (bEnable) {
            if (!pObj->IsSuspended()) {
                if (pObj->AsCreature()) {
                    if (nFadeInMs > 0) {
                        pObj->AsCreature()->SetFadeIn((short)nFadeInMs);
                    }
                    if (nFadeOutMs > 0) {
                        pObj->AsCreature()->SetFadeOut((short)nFadeOutMs);
                    }
                }
                pObj->ActivateInWorld();
                if (nEffectId > 0) {
                    PlaySpawnVisualEffect(nEffectId, pObj->m_oidSelf, 0, nEffectParam, 1, 0, 1);
                    return 0;
                }
            }
        } else {
            if (pObj->IsActiveInWorld()) {
                if (pObj->AsCreature()) {
                    if (nFadeOutMs > 0) {
                        pObj->AsCreature()->SetFadeOut((short)nFadeOutMs);
                    }
                }
                pObj->DeactivateInWorld(0);
            }
        }
    }

    return 0;
}
