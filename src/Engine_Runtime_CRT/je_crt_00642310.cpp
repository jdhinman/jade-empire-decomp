// Function: je_crt_00642310
// Address:  0x00642310 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:43:56.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642310
/*
 * Notes:
 * Role & Subsystem:
 * Resource demand and header-tagging helper in Engine_Runtime_CRT.cpp (VA 0x00642310, 46 bytes; invoked from renderer code at VA 0x005D7330). Loads an underlying Aurora `CRes` buffer on demand and stamps its 6-byte inline metadata prefix with the resource type ID and owning loader pointer.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CResObjectLoader*`) in `ECX` and no stack arguments; returns `int` (`1` on success, `0` on failure) in `EAX`. Key fields on `CResObjectLoader`:
 * - `+0x08`: `CRes* m_pRes` (virtual slot 1 at `+0x04` is `Demand()`; `GetData()` at VA `0x00664DA0` returns `[m_pRes+0x30]`).
 * - `+0x1C`: `int m_bLoaded` flag set to `1` once serviced.
 * Immediately preceding the buffer returned by `CRes::GetData()` is a 6-byte packed `CResDataHeader` (`uint16_t m_nResourceType` at `+0x00`, `void* m_pOwner` at `+0x02`).
 * 
 * Algorithm & Side Effects:
 * Calls `m_pRes->Demand()` via vtable slot 1 (`+0x04`). If `Demand()` returns `0`, returns `0` immediately without altering state. Otherwise retrieves `m_pRes->GetData()`, steps back 6 bytes to the packed header, writes `this` to `pHeader->m_pOwner` (`+0x02`) and `0x07E6` (2022) to `pHeader->m_nResourceType` (`+0x00`), sets `m_bLoaded = 1`, and returns `1`.
 * 
 * Edge Cases & Invariants:
 * Assumes `m_pRes` is non-null and that the allocated `CRes` data buffer has at least 6 bytes of reserved header prefix before `GetData()`.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) keeps `this` in `ESI`, preserves `EAX = 0` on the early-return path without a redundant `xor eax, eax`, computes `sub eax, 6`, and reuses `mov eax, 1` to both store `m_bLoaded` and return `1` (`stack_delta = 0`).
 */

#include "je_common.h"

#pragma pack(push, 1)
struct CResDataHeader {
    uint16_t m_nResourceType;
    void* m_pOwner;
};
#pragma pack(pop)

class CRes {
public:
    virtual ~CRes();
    virtual int Demand();

    void* GetData();
};

class CResObjectLoader {
public:
    unsigned char m_pad00[0x8];
    CRes* m_pRes;
    unsigned char m_pad0C[0x10];
    int m_bLoaded;

    int LoadResource();
};

int CResObjectLoader::LoadResource()
{
    if (!m_pRes->Demand())
    {
        return 0;
    }

    CResDataHeader* pHeader = reinterpret_cast<CResDataHeader*>(
        static_cast<char*>(m_pRes->GetData()) - sizeof(CResDataHeader));
    pHeader->m_pOwner = this;
    pHeader->m_nResourceType = 0x7e6;
    m_bLoaded = 1;
    return 1;
}
