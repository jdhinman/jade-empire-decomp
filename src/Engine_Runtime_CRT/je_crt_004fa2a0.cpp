// Function: je_crt_004fa2a0
// Address:  0x004fa2a0 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:39:58.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa2a0
/*
 * Notes:
 * CStore::GetBuyCost (VA 0x004fa2a0, 284 bytes, Engine_Runtime_CRT) computes the merchant buy price for an inventory slot on a BioWare Odyssey/Jade Empire CStore object (companion to CStore::GetSellCost at 0x004fa3c0). ABI: __thiscall with `this` (CStore*) in ECX, two stack arguments `nIndex` ([esp+0x4] on entry) and `pOutCost` (`int32_t*`), callee stack cleanup `ret 0x8`, returning `int32_t` boolean success in EAX (1/non-zero when base cost lookup succeeded, 0 on failure). Struct layout on CStore: +0x40 `CExoArrayList<CStorePriceOverride> m_aOverrides` (count at +0x40, capacity at +0x44, 8-byte entry array at +0x48 with `uint16_t m_nItemId` at +0x00 and `int32_t m_nPrice` at +0x04), +0x58 `float m_fPriceScale` (store buy markup multiplier), and +0x8C `CExoArrayList<CStoreItem> m_aItems` (count at +0x8C, capacity at +0x90, 8-byte item array at +0x94 with `uint16_t m_nItemId` at +0x00). Callers include NWScript command dispatcher `CNWVirtualMachineCommands::ExecuteCommandGetContainerSlotValue` (0x0048fe20, command 0x17D) and UI store logic (0x00585160, 0x00585410). Callees: `CStoreItem::ComputeBaseCost` (0x004e18e0) and `CExoDebug::AssertFailed` (0x006531f0 via `g_pExoBase->m_pDebug` at +0x08 for exobase.h lines 0x731 const operator[] and 0x72b mutable operator[]). Edge cases & invariants: Out-of-range indices (`nIndex >= m_aItems.m_nCount || nIndex < 0`) or null item pointers zero `*pOutCost` and return 0 without touching the FPU; when `ComputeBaseCost` returns 0, the float markup multiply is skipped, yet override scanning still runs and `0` is returned. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Declaring uninitialized `int32_t bResult;` with a single `return bResult;` after `if (pItem) { ... } else { bResult = 0; *pOutCost = 0; }` prevents hoisting a zeroed register into the prologue, places the three epilogues in exact binary order (post-loop reload from `[esp+0x10]`, `else` failure tail, and skipped-loop `mov eax, ecx` tail), and writing `bResult = 0;` before `*pOutCost = 0;` causes C2 to emit `xor eax, eax` and reuse EAX for `mov DWORD PTR [edx], eax` interleaved with `pop edi`/`pop esi` instead of `mov DWORD PTR [edx], 0`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    T* m_pData;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }

    const T& operator[](int32_t nIndex) const {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CStorePriceOverride {
    uint16_t m_nItemId;
    uint16_t m_nPad02;
    int32_t m_nPrice;
};

class CStoreItem {
public:
    uint16_t m_nItemId;
    uint16_t m_nPad02;
    uint32_t m_nField04;

    int32_t ComputeBaseCost(int32_t* pOutCost);
};

class CStore {
public:
    uint8_t m_pad00[0x40];
    CExoArrayList<CStorePriceOverride> m_aOverrides;
    uint8_t m_pad4C[0x0C];
    float m_fPriceScale;
    uint8_t m_pad5C[0x30];
    CExoArrayList<CStoreItem> m_aItems;

    CStoreItem* GetItem(int32_t nIndex) {
        if (nIndex < m_aItems.m_nCount && nIndex >= 0) {
            return (CStoreItem*)&((const CExoArrayList<CStoreItem>&)m_aItems)[nIndex];
        }
        return 0;
    }

    int32_t GetBuyCost(int32_t nIndex, int32_t* pOutCost);
};

int32_t CStore::GetBuyCost(int32_t nIndex, int32_t* pOutCost) {
    int32_t bResult;
    CStoreItem* pItem = GetItem(nIndex);
    if (pItem) {
        bResult = pItem->ComputeBaseCost(pOutCost);
        if (bResult) {
            *pOutCost = (int32_t)((float)(*pOutCost) * m_fPriceScale);
        }
        for (int32_t i = 0; i < m_aOverrides.m_nCount; ++i) {
            if (m_aOverrides[i].m_nItemId == pItem->m_nItemId) {
                *pOutCost = m_aOverrides[i].m_nPrice;
            }
        }
    } else {
        bResult = 0;
        *pOutCost = 0;
    }
    return bResult;
}
