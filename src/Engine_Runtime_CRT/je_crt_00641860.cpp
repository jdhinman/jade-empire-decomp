// Function: je_crt_00641860
// Address:  0x00641860 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:42:20.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641860
/*
 * Notes:
 * CResourceAsset::OnResourceServiced binds a loaded Aurora engine resource payload to its owning asset wrapper by stamping a 6-byte packed header immediately preceding the resource data buffer (Engine_Runtime_CRT.cpp / resource runtime).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CResourceAsset*` with `CResObject* m_pRes` at offset `+0x8` and `int m_bInitialized` at offset `+0x1C`.
 * - `CResObject`: Resource handle exposing a virtual readiness/service check at vtable slot 1 (byte offset `+0x4`, `IsServiced()`) and a non-virtual data buffer accessor `GetDataPointer()` (`0x00664DA0`).
 * - `CResourceBlockHeader` (`#pragma pack(push, 2)`, 6 bytes): Located immediately before the data buffer (`GetDataPointer() - 1`), containing `uint16_t m_nResourceTag` at `+0x0` and `void* m_pOwner` at `+0x2`.
 * 
 * Behavior & Side Effects:
 * - Calls `m_pRes->IsServiced()`. If `0`, returns `0` without modifying memory.
 * - Otherwise obtains `pHeader = m_pRes->GetDataPointer() - 1`, writes `this` to `pHeader->m_pOwner` (`+0x2`) and `0x0BB9` (3001) to `pHeader->m_nResourceTag` (`+0x0`), sets `m_bInitialized = 1`, and returns `1`.
 * 
 * Codegen Notes:
 * - Packing `CResourceBlockHeader` to 2-byte alignment gives `sizeof == 6`, producing `sub eax, 0x6`, `mov DWORD PTR [eax+0x2], esi`, `mov WORD PTR [eax], 0xbb9`, and `mov eax, 1; mov [esi+0x1c], eax`.
 */

#include "je_common.h"

#pragma pack(push, 2)
struct CResourceBlockHeader {
    uint16_t m_nResourceTag;
    void* m_pOwner;
};
#pragma pack(pop)

class CResObject {
public:
    virtual void VSlot00() {}
    virtual int IsServiced() { return 0; }

    CResourceBlockHeader* GetDataPointer();
};

class CResourceAsset {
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

int CResourceAsset::OnResourceServiced() {
    if (!m_pRes->IsServiced()) {
        return 0;
    }
    CResourceBlockHeader* pHeader = m_pRes->GetDataPointer() - 1;
    pHeader->m_pOwner = this;
    pHeader->m_nResourceTag = 0x0BB9;
    m_bInitialized = 1;
    return 1;
}
