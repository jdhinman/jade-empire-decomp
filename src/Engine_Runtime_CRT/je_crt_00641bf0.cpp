// Function: je_crt_00641bf0
// Address:  0x00641bf0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:42:16.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641bf0
/*
 * Notes:
 * Role & Subsystem:
 * Resource servicing and header-tagging helper (`CResObjectLoader::InitializeFromResource`), called from the Aurora renderer at 0x005D7330. Verifies that an underlying `CRes` resource has finished loading, stamps a 6-byte packed back-reference header directly before the resource payload, and marks the loader object initialized.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CResObjectLoader` instance:
 *   - `+0x08` (`CRes* m_pRes`): handle to the Aurora resource object (vtable slot 1 at `+0x04` is `OnResourceServiced()`, and 0x00664DA0 is `CRes::GetData()`).
 *   - `+0x1C` (`int m_bInitialized`): boolean flag set to 1 once the resource header is tagged.
 * - Packed 6-byte `CResBinaryHeader` at `(m_pRes->GetData() - 6)`:
 *   - `+0x00` (`uint16_t m_nResourceType`): Aurora resource type ID (`0x0BC2` / 3010).
 *   - `+0x02` (`void* m_pOwnerObject`): pointer back to `this`.
 * 
 * Algorithm & Side Effects:
 * Calls `m_pRes->OnResourceServiced()` via vtable `+0x04`. If it returns 0, immediately returns 0 without modifying state. Otherwise fetches `m_pRes->GetData()` (0x00664DA0), steps back 6 bytes, writes `this` at `+0x02` and `0x0BC2` at `+0x00`, sets `[this + 0x1C] = 1`, and returns 1.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves `this` in `esi`, reuses the zero return value in `eax` on the early exit, and reuses `mov eax, 1` for both `mov [esi+0x1C], eax` and the return value.
 */

#include "je_common.h"

#pragma pack(push, 1)
struct CResBinaryHeader {
    uint16_t m_nResourceType;
    void* m_pOwnerObject;
};
#pragma pack(pop)

class CRes {
public:
    virtual void VSlot00() = 0;
    virtual int OnResourceServiced() = 0; // +0x04

    unsigned char* GetData();
};

class CResObjectLoader {
public:
    uint32_t m_nReserved00;
    uint32_t m_nReserved04;
    CRes* m_pRes;
    uint32_t m_nReserved0C;
    uint32_t m_nReserved10;
    uint32_t m_nReserved14;
    uint32_t m_nReserved18;
    int m_bInitialized;

    int InitializeFromResource();
};

int CResObjectLoader::InitializeFromResource() {
    if (!m_pRes->OnResourceServiced()) {
        return 0;
    }
    CResBinaryHeader* pHeader = (CResBinaryHeader*)(m_pRes->GetData() - sizeof(CResBinaryHeader));
    pHeader->m_pOwnerObject = this;
    pHeader->m_nResourceType = 0x0BC2;
    m_bInitialized = 1;
    return 1;
}
