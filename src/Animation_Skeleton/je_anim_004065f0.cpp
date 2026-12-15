// Function: je_anim_004065f0
// Address:  0x004065f0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:13:42.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004065f0
/*
 * Notes:
 * Subsystem & Role:
 * Animation system deregistration method in Animation_Skeleton.cpp (CAnimationInstance::UnregisterFromAnimationSystem, corresponding to BioWare source `.\canimationsystem.cpp` line 238). Verifies that the global `CAnimationSystem` is not mid-update, clears the instance's active-registration flag bit, and removes `this` from the animation system's active instance list.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` (`CAnimationInstance*`) passed in ECX, zero stack arguments, and `void` return (`ret`). Allocates a 4-byte stack temporary via `push ecx` and preserves `esi` (`this`) and `edi` (`CAnimationSystem*`).
 * 
 * Key Struct Offsets & Fields:
 * - Global `g_pAppManager`: application manager singleton; `g_pAppManager + 0xEBA0` holds `CAnimationSystem* m_pAnimationSystem`.
 * - `CAnimationSystem + 0x04`: `int32_t m_bUpdating` — non-zero while the animation system is iterating/updating active instances; triggers a debug assertion if deregistration occurs during update.
 * - `CAnimationSystem + 0x24`: `CAnimationInstanceList m_activeInstances` — embedded list/array container supporting `Remove(CAnimationInstance* const&)`.
 * - Global `g_pExoBase`: Aurora engine base singleton; `g_pExoBase + 0x08` holds `CExoDebug* m_pExoDebug`.
 * - `CAnimationInstance + 0x1E`: `uint8_t m_nInstanceFlags` — bit 1 (`0x02`) cleared via `&= ~0x02u` (`0xFD`) to mark the instance unregistered.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Fetches `pAnimSystem = g_pAppManager->m_pAnimationSystem`.
 * 2. If `pAnimSystem->m_bUpdating != 0`, invokes `g_pExoBase->m_pExoDebug->Assert(238, ".\\canimationsystem.cpp", NULL)`.
 * 3. Clears bit 1 (`0x02`) of `this->m_nInstanceFlags`.
 * 4. Removes `this` from `pAnimSystem->m_activeInstances` via `Remove(this)`.
 * Assumes `g_pAppManager` and `m_pAnimationSystem` are non-NULL; the assertion logs a re-entrancy violation but does not abort execution before mutating `m_nInstanceFlags` and calling `Remove`.
 * 
 * Compiler Codegen Notes:
 * Passing `this` (an rvalue pointer) to `Remove(CAnimationInstance* const&)` forces MSVC .NET 2003 (`/O2`) to reserve a 4-byte stack slot (`push ecx`), compute its address into `edx` (`lea edx, [esp+0x8]`), push `edx`, and store `esi` into `[esp+0xc]` immediately before the `call`. Both `g_pAppManager` (`eax`) and `m_pAnimationSystem` (`edi`) are loaded before saving `this` in `esi`.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* pFileName, const char* pMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CAnimationInstance;

struct CAnimationInstanceList {
    void Remove(CAnimationInstance* const& pInstance);
};

struct CAnimationSystem {
    unsigned char m_pad00[0x04];
    int32_t m_bUpdating;
    unsigned char m_pad08[0x1C];
    CAnimationInstanceList m_activeInstances;
};

struct CAppManager {
    unsigned char m_pad00[0xEBA0];
    CAnimationSystem* m_pAnimationSystem;
};

extern CAppManager* g_pAppManager;

class CAnimationInstance {
public:
    unsigned char m_pad00[0x1E];
    uint8_t m_nInstanceFlags;

    void UnregisterFromAnimationSystem();
};

void CAnimationInstance::UnregisterFromAnimationSystem() {
    CAnimationSystem* pAnimSystem = g_pAppManager->m_pAnimationSystem;
    if (pAnimSystem->m_bUpdating != 0) {
        g_pExoBase->m_pExoDebug->Assert(238, ".\\canimationsystem.cpp", NULL);
    }
    m_nInstanceFlags &= ~0x02u;
    pAnimSystem->m_activeInstances.Remove(this);
}
