// Function: je_res_0064fda0
// Address:  0x0064fda0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:44:38.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fda0
/*
 * Notes:
 * CResModelAsset::OnResourceServiced binds a serviced Aurora model resource (`0x07D2` / 2002 = MDL) payload to its owning asset object by stamping a 6-byte packed header immediately preceding the resource data buffer (Resource_Scripting.cpp).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CResModelAsset*` containing `CResObject* m_pRes` at offset `+0x8` and `int m_bInitialized` at offset `+0x1C`.
 * - `CResObject`: Resource handle exposing a virtual readiness check at vtable slot 1 (byte offset `+0x4`, `IsServiced()`) and a non-virtual data accessor `GetDataPointer()` (`0x00664DA0`).
 * - `CResourceBlockHeader` (`#pragma pack(push, 2)`, 6 bytes): Located immediately before the data payload (`GetDataPointer() - 1`), holding `uint16_t m_nResourceType` at `+0x0` and `void* m_pOwner` at `+0x2`.
 * 
 * Behavior & Side Effects:
 * - Queries `m_pRes->IsServiced()`. If `0`, returns `0` without touching memory.
 * - Otherwise computes `pHeader = m_pRes->GetDataPointer() - 1`, writes `this` into `pHeader->m_pOwner` (`+0x2`) and `0x07D2` (2002) into `pHeader->m_nResourceType` (`+0x0`), sets `m_bInitialized = 1`, and returns `1`.
 * 
 * Codegen Notes:
 * - 2-byte struct packing gives `sizeof(CResourceBlockHeader) == 6`, producing `sub eax, 0x6`, `mov DWORD PTR [eax+0x2], esi`, `mov WORD PTR [eax], 0x7d2`, and `mov eax, 1; mov [esi+0x1c], eax`.
 */

#include "je_common.h"

#pragma pack(push, 2)
struct CResourceBlockHeader {
    uint16_t m_nResourceType;
    void* m_pOwner;
};
#pragma pack(pop)

class CResObject {
public:
    virtual void VSlot00() {}
    virtual int IsServiced() { return 0; }

    CResourceBlockHeader* GetDataPointer();
};

class CResModelAsset {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CResObject* m_pRes;
    uint32_t m_pad0C;
    uint32_t m_pad10;
    uint32_t m_pad14;
    uint32_t m_pad18;
    int m_bInitialized;

    int OnResourceServiced();
};

int CResModelAsset::OnResourceServiced() {
    if (!m_pRes->IsServiced()) {
        return 0;
    }
    CResourceBlockHeader* pHeader = m_pRes->GetDataPointer() - 1;
    pHeader->m_pOwner = this;
    pHeader->m_nResourceType = 0x07D2;
    m_bInitialized = 1;
    return 1;
}
