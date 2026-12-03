// Function: je_ui_0043f5b0
// Address:  0x0043f5b0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:17.940Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f5b0
/*
 * Notes:
 * Purpose: CGuiMenu::sub_0043f5b0 (UI_GUI_Menus.cpp, 79 bytes) validates a menu slot index against the menu owner's 188-byte slot array, queries the entry's inner sub-object via je_crt_0046a570(arg1), and returns the 32-bit field at offset +0xa0 of the returned object (or 0 if invalid).
 * 
 * Struct Offsets:
 * - CGuiMenu+0x0c: OwnerObj* m_pOwner
 * - OwnerObj+0x4c: SlotEntry* m_pEntries (stride 0xbc / 188 bytes: EntryObj* m_pObj at +0x00, 184 bytes trailing data)
 * - OwnerObj+0x50: uint32_t m_nCount
 * - EntryObj+0x0c: InnerObj* m_pInner
 * - ResultObj+0xa0: uint32_t m_nValue
 * 
 * ABI & Codegen Rationale: Uses __thiscall with two 4-byte stack arguments (arg1 at [esp+0x4], idx at [esp+0x8]) and ret 0x8 callee cleanup. Testing idx < m_nCount && m_pEntries[idx].m_pObj != 0 followed by an inlined bounds-checked GetEntry(idx) reproduces both the direct cmp [eax+esi],0 check (with push/pop esi) and the second redundant bounds check yielding eax=0 on failure. Assigning m_pInner to a local variable matches the mov eax,[eax+0xc]; mov edx,[esp+0x4]; push edx; mov ecx,eax sequence before calling __thiscall InnerObj::je_crt_0046a570, and returning 0 after the if-block places xor eax,eax; ret 0x8 at the end.
 * 
 * Edge Cases: Unsigned comparison (jae) safely rejects out-of-range or negative indices by returning 0, as does a null SlotEntry::m_pObj pointer. Assumes m_pOwner, m_pInner, and the je_crt_0046a570 return pointer are non-null when the slot entry is present.
 */

#include "je_common.h"

struct ResultObj {
    uint8_t pad_00[0xa0];
    uint32_t m_nValue;
};

struct InnerObj {
    ResultObj* je_crt_0046a570(uint32_t arg1);
};

struct EntryObj {
    uint8_t pad_00[0x0c];
    InnerObj* m_pInner;
};

struct SlotEntry {
    EntryObj* m_pObj;
    uint32_t pad[46];
};

struct OwnerObj {
    uint8_t pad_00[0x4c];
    SlotEntry* m_pEntries;
    uint32_t m_nCount;

    EntryObj* GetEntry(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pEntries[idx].m_pObj;
        }
        return 0;
    }
};

struct CGuiMenu {
    uint8_t pad_00[0x0c];
    OwnerObj* m_pOwner;

    uint32_t sub_0043f5b0(uint32_t arg1, uint32_t idx);
};

uint32_t CGuiMenu::sub_0043f5b0(uint32_t arg1, uint32_t idx) {
    if (idx < m_pOwner->m_nCount && m_pOwner->m_pEntries[idx].m_pObj != 0) {
        InnerObj* pInner = m_pOwner->GetEntry(idx)->m_pInner;
        return pInner->je_crt_0046a570(arg1)->m_nValue;
    }
    return 0;
}
