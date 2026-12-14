// Function: je_crt_00519700
// Address:  0x00519700 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:50:42.400Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519700
/*
 * Notes:
 * CResourceClient::FindResource forwards a key and a 4-byte by-value handle wrapper to the global resource registry singleton's lookup routine.
 * 
 * Parameters and key fields:
 * - `nKey` (`uint32_t`, `[esp + 0x04]` at entry): lookup key or object/resource identifier forwarded as the first argument to `CResourceRegistry::LookupResource` (`0x0051abe0`).
 * - `hResource` (`CResourceHandle`, `[esp + 0x08]` at entry): 4-byte handle wrapper passed by value whose copy constructor performs a self-assignment guard (`if (this != &rhs) m_nId = rhs.m_nId;`).
 * - Global `g_pResourceRegistry` (`0x0076cb00`, `CResourceRegistry*`): singleton pointer loaded into `ecx` for the `__thiscall` dispatch to `LookupResource`.
 * 
 * Algorithm and side effects:
 * 1. Reserves 4 bytes on the stack (`push ecx`) for the outgoing by-value `CResourceHandle` parameter of `LookupResource`.
 * 2. Inlines `CResourceHandle`'s copy constructor into the outgoing argument slot (`eax = esp`, `ecx = &hResource`), copying `m_nId` only when the destination and source addresses differ (`cmp eax, ecx; je`).
 * 3. Loads `nKey` from `[esp + 0x08]` and `g_pResourceRegistry` from `0x0076cb00`, pushes `nKey`, and invokes `LookupResource(nKey, hResource)` (`0x0051abe0`), which cleans both outgoing arguments (`ret 0x8`).
 * 4. Returns the result in `eax` and cleans its own 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Edge cases and invariants:
 * - `g_pResourceRegistry` must be initialized and non-null before calling; no null check is performed.
 * - The `cmp eax, ecx` self-copy check can never be true for a fresh outgoing argument slot, but remains in the generated code because MSVC 7.1 does not eliminate address inequality between stack slots inside an inlined copy constructor.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` emits the 1-byte `push ecx` to allocate the 4-byte outgoing struct slot, constructs the argument in place via the inlined copy constructor, and lets the callee pop all 8 argument bytes before returning with `ret 0x8` (36 bytes, 12 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CResourceHandle {
public:
    uint32_t m_nId;

    CResourceHandle(const CResourceHandle& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

class CResourceRegistry {
public:
    void* LookupResource(uint32_t nKey, CResourceHandle hResource);
};

extern CResourceRegistry* g_pResourceRegistry;

class CResourceClient {
public:
    void* FindResource(uint32_t nKey, CResourceHandle hResource);
};

void* CResourceClient::FindResource(uint32_t nKey, CResourceHandle hResource) {
    return g_pResourceRegistry->LookupResource(nKey, hResource);
}
