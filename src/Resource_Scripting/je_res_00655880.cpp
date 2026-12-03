// Function: je_res_00655880
// Address:  0x00655880 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:23.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655880
/*
 * Notes:
 * Purpose: CExoResMan::sub_00655880 (Resource_Scripting.cpp, 0x00655880, 142 bytes) searches a linked list of resource key tables (CKeyTableList*) for a resource identified by a CResRef (arg2, const CResRef&) and 16-bit resource type ID (arg3, uint16_t). It returns 1 on the first match and 0 if the list is empty or no eligible key table contains the resource.
 * 
 * Struct Offsets & Callees:
 * - CKeyTableList +0x00 (m_pHead): head node cursor; passed by value to je_game_00654b90 (GetAtPos) and by reference/pointer to je_game_00654bc0 (GetNext, which advances pos and returns the next entry).
 * - CKeyTableEntry +0x10 (m_bUnavailable): must be 0 for the table to be queried via je_res_00661900 (FindResource(const CResRef&, uint16_t)).
 * - CKeyTableEntry +0x14 (m_nTableFilter): optional table type/scope filter checked whenever arg6 (filter) is non-zero.
 * 
 * ABI & Codegen Rationale: Declared as a 6-argument __thiscall member function (ret 0x18; unused this pointer). Under MSVC .NET 2003 /O2 /Oy, the address-taken local cursor pos is coalesced directly into the dead stack slot of arg1 ([esp+0x14]), eliminating any sub esp prologue. Typing arg2 as const CResRef& and arg3 as uint16_t matches the exact loop-invariant hoist ordering (edi then ebx) and 16-byte loop alignment (lea esp, [esp+0x0]).
 * 
 * Edge Cases: If filter != 0, entry->m_nTableFilter (+0x14) is checked before testing entry != NULL, mirroring the original short-circuit order. When a match is found, *outEntry (arg4) and *outData (arg5) are only written when outEntry is non-null; if outEntry is non-null, outData is assumed valid without an independent null check.
 */

#include "je_common.h"

struct CKeyTableEntry {
    uint32_t m_nReserved00;
    uint32_t m_nReserved04;
    uint32_t m_nReserved08;
    uint32_t m_nReserved0C;
    uint32_t m_bUnavailable;
    uint32_t m_nTableFilter;

    void* FindResource(const CResRef& resRef, uint16_t resType);
};

struct CKeyTableList {
    void* m_pHead;

    CKeyTableEntry* GetAtPos(void* pos);
    CKeyTableEntry* GetNext(void*& pos);
};

struct CExoResMan {
    int32_t sub_00655880(
        CKeyTableList* list,
        const CResRef& resRef,
        uint16_t resType,
        CKeyTableEntry** outEntry,
        void** outData,
        uint32_t filter);
};

int32_t CExoResMan::sub_00655880(
    CKeyTableList* list,
    const CResRef& resRef,
    uint16_t resType,
    CKeyTableEntry** outEntry,
    void** outData,
    uint32_t filter)
{
    void* pos = list->m_pHead;
    if (pos != 0) {
        CKeyTableEntry* entry = list->GetAtPos(pos);
        while (pos != 0) {
            if (filter == 0 || entry->m_nTableFilter == filter) {
                if (entry != 0 && entry->m_bUnavailable == 0) {
                    void* data = entry->FindResource(resRef, resType);
                    if (data != 0) {
                        if (outEntry != 0) {
                            *outEntry = entry;
                            *outData = data;
                        }
                        return 1;
                    }
                }
            }
            entry = list->GetNext(pos);
        }
    }
    return 0;
}
