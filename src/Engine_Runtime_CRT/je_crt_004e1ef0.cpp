// Function: je_crt_004e1ef0
// Address:  0x004e1ef0 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:39:46.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1ef0
/*
 * Notes:
 * Engine Subsystem & Purpose: CGameObject_Inventory::GetItemActive(int nIndex) const (VA 0x004E1EF0, 172 bytes, Engine_Runtime_CRT.cpp) determines whether the inventory slot at zero-based index nIndex is currently active/visible to the player by evaluating its associated campaign plot-boolean bit in the global script variable table. Called by CPanelInventory::BuildItemList (0x005849F0) while populating the inventory UI list.
 * 
 * Calling Convention & Register Mapping: __thiscall member method taking this in ECX (preserved in ESI across the slot lookup and later reused for nBit) and 1 stack argument nIndex at [esp+0x8] (callee cleans 4 bytes via ret 0x4, loaded into EBX). The global variable table pointer pVars is held in EDI across the lookup and passed in ECX to CScriptVarTable::GetInt. Returns 1 (active) or 0 (inactive/out-of-range) in EAX.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CAppManager (g_pAppManager): +0xA0 CServerExoApp* m_pServer.
 * - CServerExoApp: +0x10C embedded CScriptVarTable m_globalVars (returned by GetVarTable()).
 * - CGameObject_Inventory: +0x00 uint32_t m_nPad00 (owner pointer), +0x04 CExoArrayList<CInventorySlot> m_aSlots (+0x04 int m_nNum, +0x08 int m_nArraySize, +0x0C CInventorySlot* m_pElement).
 * - CInventorySlot (8 bytes): +0x00 int m_nItemId (packed item ID/type/count), +0x04 int m_nPlotFlag (plot boolean bit index; negative means unconditionally active).
 * - Callees: CExoDebug::WriteAssert (0x006531F0) via g_pExoBase->m_pDebug (+0x08) at exobase.h line 0x731 (1841) on out-of-bounds const CExoArrayList::operator[] access, and CScriptVarTable::GetInt(uint32_t, uint16_t) (0x00472A10) queried with key ((nBit / 32) | 0x80000000, 0) to retrieve the packed 32-bit plot flag word.
 * 
 * Edge Cases & Invariants: Out-of-bounds nIndex (< 0 or >= m_nNum) returns 0 without dereferencing m_pElement. A negative m_nPlotFlag (e.g., -1) short-circuits and returns 1 without querying CScriptVarTable. Otherwise the bit at (nBit % 32) is tested and normalized to 0 or 1.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Splitting GetSlot(nIndex) from const CExoArrayList::operator[] reproduces the double m_nNum comparison and the post-lea jmp/xor eax,eax null path with immediate push 0x0 in WriteAssert. Declaring an uninitialized local int bActive assigned across all branches breaks the VC7.1 Chaitin-Briggs register-coloring tie in favor of EBX=nIndex and EDI=pVars without materializing a zero register in EBP, matching all 67 target instructions identically.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CInventorySlot {
    int m_nItemId;
    int m_nPlotFlag;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    const T& operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x731, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CScriptVarTable {
    uint32_t GetInt(uint32_t nVarId, uint16_t nType);
};

struct CServerExoApp {
    uint8_t m_pad00[0x10C];
    CScriptVarTable m_globalVars;

    CScriptVarTable* GetVarTable() {
        return &m_globalVars;
    }
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServer;
};

extern CAppManager* g_pAppManager;

struct CGameObject_Inventory {
    uint32_t m_nPad00;
    CExoArrayList<CInventorySlot> m_aSlots;

    const CInventorySlot* GetSlot(int nIndex) const {
        if (nIndex < m_aSlots.m_nNum && nIndex >= 0) {
            return &m_aSlots[nIndex];
        }
        return 0;
    }

    int GetItemActive(int nIndex) const;
};

int CGameObject_Inventory::GetItemActive(int nIndex) const {
    int bActive;
    CScriptVarTable* pVars = g_pAppManager->m_pServer->GetVarTable();
    const CInventorySlot* pSlot = GetSlot(nIndex);
    if (pVars && pSlot) {
        int nBit = pSlot->m_nPlotFlag;
        if (nBit < 0) {
            bActive = 1;
        } else {
            uint32_t nWord = pVars->GetInt((nBit / 32) | 0x80000000, 0);
            bActive = (nWord & (1 << (nBit % 32))) != 0;
        }
    } else {
        bActive = 0;
    }
    return bActive;
}
