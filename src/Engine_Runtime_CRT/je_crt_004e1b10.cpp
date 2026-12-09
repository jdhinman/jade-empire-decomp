// Function: je_crt_004e1b10
// Address:  0x004e1b10 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:46.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1b10
/*
 * Notes:
 * Subsystem: Inventory / GFF Resource Serialization (`CResGFF`, `CResList`, `CResStruct`, `CInventoryList`).
 * 
 * Role: `CInventoryList::SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct)` (`__thiscall`, 2 stack parameters) serializes an array of 8-byte inventory entries into a GFF `"ItemList"` field attached to `pResStruct`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `edi`): Owning inventory list container.
 *   - `+0x4`: `CExoArrayList<CInventoryEntry> m_aItems`:
 *     - `+0x4`: `int m_nNum`
 *     - `+0x8`: `int m_nAllocated`
 *     - `+0xc`: `CInventoryEntry* m_pElements` (8-byte elements, indexed via `eax + esi*8`)
 * - `pResGFF` (`[esp+0x14]`, cached in `ebx`): Target GFF writer object.
 * - `pResStruct` (`[esp+0x20]`): Parent GFF structure receiving the `"ItemList"` list.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs local `CResList list` (two `int`s initialized to `-1` at `[esp+0x10]` and `[esp+0x14]`) and `CResStruct itemStruct` (one `int` initialized to `-1` at `[esp+0xc]`) in a `0xc`-byte stack frame.
 * 2. Calls `pResGFF->AddList(&list, pResStruct, "ItemList")` (`0x6523f0`) to create the GFF list field.
 * 3. Iterates `i` (`esi`) from `0` while `i < m_aItems.m_nNum`:
 *    - Appends a new struct element of type `0` to `list` via `pResGFF->AddListElement(&itemStruct, &list, 0)` (`0x651140`).
 *    - Indexes `m_aItems[i]` with inlined `CExoArrayList::operator[]` bounds checking (`exobase.h` line `0x72b`) and calls `m_aItems[i].SaveToGFF(pResGFF, &itemStruct)` (`0x4e1610`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` materializes `-1` once via `or eax, 0xffffffff` and stores all three descriptor fields (`list.m_nIndex`, `list.m_nSize`, `itemStruct.m_nIndex`) consecutively before invoking `AddList`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailure(
                0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CResList {
    int m_nIndex;
    int m_nSize;

    CResList() : m_nIndex(-1), m_nSize(-1) {}
};

struct CResStruct {
    int m_nIndex;

    CResStruct() : m_nIndex(-1) {}
};

struct CResGFF {
    int AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int AddListElement(CResStruct* pStruct, CResList* pList, unsigned int nType);
};

struct CInventoryEntry {
    int m_nItemID;
    int m_nCount;

    void SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct);
};

class CInventoryList {
public:
    unsigned char m_pad00[0x4];
    CExoArrayList<CInventoryEntry> m_aItems;

    void SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct);
};

void CInventoryList::SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct) {
    CResList list;
    CResStruct itemStruct;

    pResGFF->AddList(&list, pResStruct, "ItemList");

    for (int i = 0; i < m_aItems.m_nNum; ++i) {
        pResGFF->AddListElement(&itemStruct, &list, 0);
        m_aItems[i].SaveToGFF(pResGFF, &itemStruct);
    }
}
