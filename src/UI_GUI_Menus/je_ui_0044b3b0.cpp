// Function: je_ui_0044b3b0
// Address:  0x0044b3b0 (553 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:31.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044b3b0
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method (VA 0x0044B3B0, 553 bytes, 2 stack args, ret 0x8, 0x7c-byte local frame) that resolves a hierarchical menu entry chain and dispatches a constructed 0x40-byte MenuAction record for each ancestor from root down to the requested entry, returning the final resolved integer value (or 0 on invalid slot/list). Key struct layouts: MenuController (`this`) stores a nested SlotArray at +0x4c (`m_pSlots` array of 0xbc-byte MenuSlot entries whose offset +0x00 holds `MenuEntryList*`, and `uint32_t m_nSlotCount` at +0x50), `BaseOffsetInfo*` at +0x54 (providing an additive integer offset at +0x04), and `int32_t m_nMaxEntries` at +0x58. MenuEntryList stores `MenuEntry*` at +0x00 (stride 0x30 bytes, with signed `m_nParent` at +0x08 and `m_nValue` at +0x14), signed `m_nCount` at +0x04, and `int32_t m_bUseOffset` at +0x1c. MenuContext (`pContext`, arg2) supplies vtable slots +0x11c (`GetSlotIndex`) and +0x124 (`GetFlagByte`), plus `MenuDispatcher*` at +0x358. MenuAction (`0x40` bytes on stack at `[esp+0x4c]`, default-constructed via `je_crt_00435aa0` with trivial destructor so `/EHsc` emits no SEH frame) holds `m_nValue` (+0x00), `m_nEntryIdx` (+0x04), `m_nSlotIdx` (+0x08), `m_bFlagByte` (+0x0c), `m_nField2c` (+0x2c, zeroed), and `m_bHasParent` (+0x30). ABI/codegen rationale: encapsulating `m_pSlots`/`m_nSlotCount` inside a nested `SlotArray` with an inline `GetList` helper matches MSVC .NET 2003's non-CSE'd repeated `idx < m_nSlotCount` bounds checks and `idx * 0xbc` CSE spill; avoiding any `char`/`uint8_t` array >= 5 bytes inside `MenuAction` keeps `/GS` from emitting a stack cookie; and indexing `(*GetList(nSlotIdx))[aChain[nCount]]` directly preserves exact evaluation order. Edge cases: returns 0 if the slot index is out of range, the list pointer is null, or `m_nCount` falls outside `[0, m_nMaxEntries]`; caps parent traversal at 10 entries (`aChain[10]`, breaking on sentinel 200, -1, or depth >= 10) and asserts at line 0x251 on out-of-bounds list indexing.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct MenuEntry {
    uint32_t pad00;
    uint32_t pad04;
    int32_t m_nParent;
    uint32_t pad0c;
    uint32_t pad10;
    int32_t m_nValue;
    uint32_t pad18[6];

    int32_t GetParent() const {
        return (m_nParent < 0) ? 200 : m_nParent;
    }
};

struct MenuEntryList {
    MenuEntry *m_pData;
    int32_t m_nCount;
    uint32_t pad08[5];
    int32_t m_bUseOffset;

    MenuEntry *FindEntry(int32_t nId);

    MenuEntry &operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSystem->logger->Report(0x251, g_szAssertFile, 0);
        }
        return m_pData[idx];
    }
};

struct MenuSlot {
    MenuEntryList *m_pList;
    uint32_t pad04[46];
};

struct BaseOffsetInfo {
    uint32_t pad00;
    int32_t m_nBaseOffset;
};

struct MenuAction {
    int32_t m_nValue;
    int32_t m_nEntryIdx;
    uint32_t m_nSlotIdx;
    uint8_t m_bFlagByte;
    uint8_t pad0d;
    uint8_t pad0e;
    uint8_t pad0f;
    uint32_t pad10[7];
    int32_t m_nField2c;
    int32_t m_bHasParent;
    uint32_t pad34[3];

    MenuAction();
};

struct MenuDispatcher {
    void Dispatch(MenuAction *pAction, int32_t nZero);
};

struct MenuContext {
    virtual void vfn_00();
    virtual void vfn_01();
    virtual void vfn_02();
    virtual void vfn_03();
    virtual void vfn_04();
    virtual void vfn_05();
    virtual void vfn_06();
    virtual void vfn_07();
    virtual void vfn_08();
    virtual void vfn_09();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void vfn_22();
    virtual void vfn_23();
    virtual void vfn_24();
    virtual void vfn_25();
    virtual void vfn_26();
    virtual void vfn_27();
    virtual void vfn_28();
    virtual void vfn_29();
    virtual void vfn_30();
    virtual void vfn_31();
    virtual void vfn_32();
    virtual void vfn_33();
    virtual void vfn_34();
    virtual void vfn_35();
    virtual void vfn_36();
    virtual void vfn_37();
    virtual void vfn_38();
    virtual void vfn_39();
    virtual void vfn_40();
    virtual void vfn_41();
    virtual void vfn_42();
    virtual void vfn_43();
    virtual void vfn_44();
    virtual void vfn_45();
    virtual void vfn_46();
    virtual void vfn_47();
    virtual void vfn_48();
    virtual void vfn_49();
    virtual void vfn_50();
    virtual void vfn_51();
    virtual void vfn_52();
    virtual void vfn_53();
    virtual void vfn_54();
    virtual void vfn_55();
    virtual void vfn_56();
    virtual void vfn_57();
    virtual void vfn_58();
    virtual void vfn_59();
    virtual void vfn_60();
    virtual void vfn_61();
    virtual void vfn_62();
    virtual void vfn_63();
    virtual void vfn_64();
    virtual void vfn_65();
    virtual void vfn_66();
    virtual void vfn_67();
    virtual void vfn_68();
    virtual void vfn_69();
    virtual void vfn_70();
    virtual uint32_t GetSlotIndex();
    virtual void vfn_72();
    virtual uint8_t GetFlagByte();

    uint32_t pad04[0xd5];
    MenuDispatcher *m_pDispatcher;
};

struct MenuController {
    uint32_t pad00[0x13];
    struct SlotArray {
        MenuSlot *m_pSlots;
        uint32_t m_nSlotCount;
        MenuEntryList *GetList(uint32_t idx) {
            if (idx < m_nSlotCount) {
                return m_pSlots[idx].m_pList;
            }
            return 0;
        }
    } m_aSlots;
    BaseOffsetInfo *m_pBaseInfo;
    int32_t m_nMaxEntries;

    MenuEntryList *GetList(uint32_t idx) {
        return m_aSlots.GetList(idx);
    }

    int32_t sub_0044b3b0(int32_t nEntryId, MenuContext *pContext);
};

int32_t MenuController::sub_0044b3b0(int32_t nEntryId, MenuContext *pContext) {
    uint32_t nSlotIdx = pContext->GetSlotIndex();
    uint8_t bFlagByte = pContext->GetFlagByte();
    int32_t nCount = 0;
    int32_t aChain[10];
    aChain[0] = nEntryId;
    int32_t nResult = -1;

    if (GetList(nSlotIdx) == 0 ||
        GetList(nSlotIdx)->m_nCount > m_nMaxEntries ||
        GetList(nSlotIdx)->m_nCount < 0) {
        return 0;
    }

    MenuEntry *pEntry = GetList(nSlotIdx)->FindEntry(nEntryId);
    int32_t nParent = pEntry->GetParent();
    int32_t bHasParent = 0;

    while (nParent != 200 && nParent != -1) {
        nCount++;
        if (nCount >= 10) {
            break;
        }
        aChain[nCount] = nParent;
        nParent = (*GetList(nSlotIdx))[nParent].GetParent();
        bHasParent = 1;
    }

    MenuAction action;
    for (; nCount >= 0; nCount--) {
        nResult = (*GetList(nSlotIdx))[aChain[nCount]].m_nValue;
        if (GetList(nSlotIdx)->m_bUseOffset != 0) {
            nResult += m_pBaseInfo->m_nBaseOffset;
        }
        action.m_nValue = nResult;
        action.m_nEntryIdx = aChain[nCount];
        action.m_nSlotIdx = nSlotIdx;
        action.m_bFlagByte = bFlagByte;
        action.m_nField2c = 0;
        action.m_bHasParent = bHasParent;
        pContext->m_pDispatcher->Dispatch(&action, 0);
    }

    return nResult;
}
