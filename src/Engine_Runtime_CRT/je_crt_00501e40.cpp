// Function: je_crt_00501e40
// Address:  0x00501e40 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:44.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00501e40
/*
 * Notes:
 * Cleanup helper in `Engine_Runtime_CRT.cpp` (`CExoRegisteredObject::ClearRegistration`) that unregisters the object via a `__cdecl` helper and clears its registration handle at offset +0xc0 when currently registered.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns `void` (`ret`).
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and caches `this` from ECX in ESI.
 * 2. Tests `this->m_pRegistrationHandle` at `[esi+0xc0]` against null (`cmp dword ptr [esi+0xc0], 0; je done`).
 * 3. When non-null, pushes `this` (ESI), calls `UnregisterObjectInstance(this)` (`__cdecl`), cleans the 4-byte stack argument (`add esp, 0x4`), and resets `this->m_pRegistrationHandle` at `[esi+0xc0]` to `0`.
 * 4. Restores ESI and returns.
 * 
 * Edge cases and codegen notes:
 * - Idempotent: calling `ClearRegistration()` when `m_pRegistrationHandle` is already null skips the unregister call and returns immediately.
 * - Exact 33-byte, 10-instruction MSVC 7.1 `/O2` match (`stack_delta=0`).
 */

class CExoRegisteredObject;
extern "C" void __cdecl UnregisterObjectInstance(CExoRegisteredObject* pObject);

class CExoRegisteredObject {
public:
    unsigned char m_pad00[0xc0];
    void* m_pRegistrationHandle;

    void ClearRegistration();
};

void CExoRegisteredObject::ClearRegistration() {
    if (m_pRegistrationHandle != 0) {
        UnregisterObjectInstance(this);
        m_pRegistrationHandle = 0;
    }
}
