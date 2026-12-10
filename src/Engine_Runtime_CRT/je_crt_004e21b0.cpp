// Function: je_crt_004e21b0
// Address:  0x004e21b0 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:35:23.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e21b0
/*
 * Notes:
 * Role & Subsystem:
 * CItemInventory::LoadFromGFF (VA 0x004e21b0, 248 bytes, Engine_Runtime_CRT.cpp) deserializes an inventory's `"ItemList"` field from a GFF resource structure, loads each individual item entry, filters restricted category-6 items for player-owned inventories under active restriction mode, and appends valid items to the inventory.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CItemInventory*`): holds `CInventoryOwner* m_pOwner` at offset `+0x00`, which provides virtual `IsPlayerCharacter()` at vtable offset `+0x28`.
 * - `pRes` (`CResGFF*`): GFF reader providing `GetList` (0x006518b0), `GetListCount` (0x00651030), and `GetListElement` (0x00651090).
 * - `pStruct` (`CResStruct*`): parent GFF structure containing the `"ItemList"` field.
 * - Local `CResList` (8 bytes, 8-byte aligned): two 32-bit fields initialized to `-1`.
 * - Local `CResStruct` (4 bytes): single 32-bit struct ID initialized to `-1`.
 * - Local `CInventoryItem` (8 bytes): `uint16_t m_nItemID` (`+0x00`), `uint8_t m_bFlag2` (`+0x02`), `uint8_t m_bFlag3` (`+0x03`), `int32_t m_nStackSize` (`+0x04`, initialized to `-1`); exposes `LoadFromGFF` (0x004e1590) and `GetCategory` (0x004e1930).
 * - Global `g_pServerExoApp` (`0x0076c924`): dereferences `m_pInternal` at `+0xa0` and compares `m_nRestrictionMode` (`int32_t` at `+0x350`) against `1`.
 * 
 * Algorithm & Side Effects:
 * Constructs default `CResList` and `CResStruct` locals and queries `pRes->GetList(&cItemList, pStruct, "ItemList")`. If present, iterates `i` from `0` while `i < pRes->GetListCount(&cItemList)` (re-querying `GetListCount` each iteration). For each valid element retrieved by `GetListElement(&cItemStruct, &cItemList, i)`, constructs a fresh `CInventoryItem`, calls `cItem.LoadFromGFF(pRes, &cItemStruct)`, and checks whether `m_pOwner` is non-null, `m_pOwner->IsPlayerCharacter()` returns nonzero, `g_pServerExoApp->m_pInternal->m_nRestrictionMode == 1`, and `cItem.GetCategory() == 6`. Matching items are skipped; all others are inserted via `CItemInventory::AddItem(&cItem)` (0x004e2050). Always returns `1`.
 * 
 * Edge Cases & Codegen Details:
 * Because `CResList` carries 8-byte alignment, MSVC 7.1 emits `push ebp; mov ebp, esp; and esp, 0xfffffff8; sub esp, 0x1c` so the 8-byte locals sit on 8-byte boundaries. Assigning `m_bFlag2`, `m_bFlag3`, `m_nItemID`, and `m_nStackSize` in the `CInventoryItem` constructor body reproduces the exact byte/word/dword initialization order with zeroed `ebx` before `LoadFromGFF`.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nStructID;
    CResStruct() : m_nStructID(-1) {}
};

struct CResList {
    union {
        uint64_t m_nAlign;
        struct {
            int32_t m_nData1;
            int32_t m_nData2;
        };
    };
    CResList() : m_nData1(-1), m_nData2(-1) {}
};

struct CResGFF {
    int32_t GetList(CResList* pList, CResStruct* pStruct, const char* szFieldID);
    uint32_t GetListCount(CResList* pList);
    int32_t GetListElement(CResStruct* pStruct, CResList* pList, uint32_t nIndex);
};

struct CInventoryItem {
    uint16_t m_nItemID;
    uint8_t  m_bFlag2;
    uint8_t  m_bFlag3;
    int32_t  m_nStackSize;

    CInventoryItem() {
        m_bFlag2 = 0;
        m_bFlag3 = 0;
        m_nItemID = 0;
        m_nStackSize = -1;
    }

    void LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
    uint8_t GetCategory();
};

struct CInventoryOwner {
    virtual ~CInventoryOwner();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual int32_t IsPlayerCharacter();
};

struct CServerExoAppInternal {
    uint8_t  m_pad00[0x350];
    int32_t  m_nRestrictionMode;
};

struct CServerExoApp {
    uint8_t                m_pad00[0xa0];
    CServerExoAppInternal* m_pInternal;
};

extern CServerExoApp* g_pServerExoApp;

struct CItemInventory {
    CInventoryOwner* m_pOwner;

    void AddItem(CInventoryItem* pItem);
    int32_t LoadFromGFF(CResGFF* pRes, CResStruct* pStruct);
};

int32_t CItemInventory::LoadFromGFF(CResGFF* pRes, CResStruct* pStruct) {
    CResList cItemList;
    CResStruct cItemStruct;

    if (pRes->GetList(&cItemList, pStruct, "ItemList")) {
        for (uint32_t i = 0; i < pRes->GetListCount(&cItemList); i++) {
            if (pRes->GetListElement(&cItemStruct, &cItemList, i)) {
                CInventoryItem cItem;
                cItem.LoadFromGFF(pRes, &cItemStruct);
                if (m_pOwner != 0 &&
                    m_pOwner->IsPlayerCharacter() &&
                    g_pServerExoApp->m_pInternal->m_nRestrictionMode == 1 &&
                    cItem.GetCategory() == 6) {
                    continue;
                }
                AddItem(&cItem);
            }
        }
    }
    return 1;
}
