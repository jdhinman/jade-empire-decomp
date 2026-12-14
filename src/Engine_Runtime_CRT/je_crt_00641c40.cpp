// Function: je_crt_00641c40
// Address:  0x00641c40 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:42:26.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641c40
/*
 * Notes:
 * Role & Subsystem: Resource demand and header-tagging method in Engine_Runtime_CRT.cpp (VA 0x00641C40, 46 bytes), called from Aurora renderer setup code at 0x005D7330. Ensures the underlying Aurora resource object is demanded into memory and initializes its 6-byte packed prefix header with the owner pointer and resource type ID 0x0BC3 (3011).
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args) returning an int32 boolean status in EAX. CResDataWrapper holds a CResObject* m_pRes pointer at offset +0x08 and an int32 m_bLoaded flag at offset +0x1C. CResObject provides a virtual Demand() method at vtable offset +0x04 (slot 1) and a non-virtual GetData() accessor (0x00664DA0) returning the data buffer pointer from CResObject+0x30. Immediately preceding the returned data buffer is a 1-byte-packed 6-byte CResDataHeader containing uint16 m_nResType (+0x00) and void* m_pOwner (+0x02).
 * 
 * Algorithm, Side Effects & Edge Cases: Invokes m_pRes->Demand(); if it returns 0, immediately returns 0 without modifying m_bLoaded or the resource buffer. On success, fetches the resource buffer via GetData(), steps back 6 bytes to the prefix header, writes m_pOwner = this and m_nResType = 0x0BC3, sets m_bLoaded = 1, and returns 1. Assumes m_pRes is non-null and its allocated buffer includes the 6-byte header prefix.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 reuses EAX=0 on the early return, emits `sub eax, 6` for pointer subtraction on the packed 6-byte struct, writes `[eax+2]` then `[eax]`, and loads `eax = 1` once to both store `[esi+0x1C]` and return 1.
 */

#include "je_common.h"

#pragma pack(push, 1)
struct CResDataHeader {
    uint16_t m_nResType;
    void* m_pOwner;
};
#pragma pack(pop)

class CResObject {
public:
    virtual ~CResObject();
    virtual int32_t Demand();

    void* GetData();
};

class CResDataWrapper {
public:
    uint8_t m_pad00[0x08];
    CResObject* m_pRes;
    uint8_t m_pad0C[0x10];
    int32_t m_bLoaded;

    int32_t LoadResourceData();
};

int32_t CResDataWrapper::LoadResourceData() {
    if (!m_pRes->Demand()) {
        return 0;
    }

    CResDataHeader* pHeader = static_cast<CResDataHeader*>(m_pRes->GetData()) - 1;
    pHeader->m_pOwner = this;
    pHeader->m_nResType = 0x0BC3;
    m_bLoaded = 1;
    return 1;
}
