// Function: je_crt_0058a140
// Address:  0x0058a140 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:33:42.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a140
/*
 * Notes:
 * CGuiQuickStylePicker::OnStylePicked (VA 0x0058a140, Engine_Runtime_CRT.cpp) handles confirming a martial style selection inside the quick-style radial/picker UI, assigning the chosen style to the player's target quick slot, refreshing the HUD quick-style bar, and activating or queuing the style depending on combat state.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiQuickStylePicker instance; +0x0028 CGuiScreenOwner* m_pOwner, +0x02C4 CGuiListContainer m_listContainer, +0x1A58 CQuickStyleEntryList m_aStyleEntries (count +0x0, cap +0x4, SQuickStyleEntry** +0x8), +0x1A64 int32_t m_nTargetSlot.
 * - nEventId ([esp+4]), pSender ([esp+8]): standard GUI event parameters (unused, ret 0x8).
 * - CGuiListItem +0x4C (int32_t m_nEntryIndex); SQuickStyleEntry +0x18 (uint32_t m_nStyleId).
 * - CSWSCreature: +0x588 m_nCombatState, +0x810 m_aQuickStyles[10], +0x838 m_nPendingStyleId, vtable +0x11C GetActiveStyleId().
 * - CGuiHudRoot +0x6C CGuiQuickStyleBar* (vtable +0x68 RefreshSlots(int32_t), +0x74 SelectSlot(uint8_t, int32_t)).
 * 
 * Algorithm & Side Effects:
 * 1. Plays UI sound 0x51 via m_pOwner->GetHudRoot()->PlayUISound (0x005613a0) and queries the focused item via GetSelectedItem (0x00521c00), returning early if null.
 * 2. Reads m_aStyleEntries[nIndex]->m_nStyleId (bounds-checked with ExoBase assert at line 0x72B) and writes it into pPlayer->m_aQuickStyles[m_nTargetSlot].
 * 3. If the HUD quick-style bar exists, calls RefreshSlots(0), determines nTargetStyle from GetRefAt(nIndex)->m_nStyleId (0x0040a8e0) when nIndex > 0 or pPlayer->GetActiveStyleId() otherwise, and either invokes SelectSlot((uint8_t)m_nTargetSlot, 1) when in combat or stores m_nPendingStyleId = nTargetStyle.
 * 
 * Compiler Codegen Notes:
 * Inline CGuiHudRoot::GetQuickStyleBar() aligns ECX directly on both virtual quick-bar calls, producing an exact 80/80 instruction match.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SQuickStyleEntry {
    uint8_t m_pad00[0x18];
    uint32_t m_nStyleId;
};

struct CQuickStyleEntryList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    SQuickStyleEntry** m_ppData;

    SQuickStyleEntry* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_ppData[nIndex];
    }

    SQuickStyleEntry*& GetRefAt(int32_t nIndex);
};

class CSWSCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70();
    virtual uint32_t GetActiveStyleId();

    uint8_t m_pad04[0x584];
    int32_t m_nCombatState;
    uint8_t m_pad58C[0x284];
    uint32_t m_aQuickStyles[10];
    uint32_t m_nPendingStyleId;
};

class CServerExoApp {
public:
    CSWSCreature* GetPlayerCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiQuickStyleBar {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25();
    virtual void RefreshSlots(int32_t bImmediate);
    virtual void V27(); virtual void V28();
    virtual void SelectSlot(uint8_t nSlot, int32_t bImmediate);
};

class CGuiHudRoot {
public:
    uint8_t m_pad00[0x6C];
    CGuiQuickStyleBar* m_pQuickStyleBar;

    void PlayUISound(int32_t nSoundId);
    CGuiQuickStyleBar* GetQuickStyleBar() { return m_pQuickStyleBar; }
};

class CGuiScreenOwner {
public:
    virtual CGuiHudRoot* GetHudRoot();
};

class CGuiListItem {
public:
    uint8_t m_pad00[0x4C];
    int32_t m_nEntryIndex;
};

class CGuiListContainer {
public:
    CGuiListItem* GetSelectedItem();
};

class CGuiQuickStylePicker {
public:
    uint8_t m_pad00[0x28];
    CGuiScreenOwner* m_pOwner;
    uint8_t m_pad2C[0x298];
    CGuiListContainer m_listContainer;
    uint8_t m_pad2C5[0x1793];
    CQuickStyleEntryList m_aStyleEntries;
    int32_t m_nTargetSlot;

    void OnStylePicked(int32_t nEventId, void* pSender);
};

void CGuiQuickStylePicker::OnStylePicked(int32_t nEventId, void* pSender) {
    m_pOwner->GetHudRoot()->PlayUISound(0x51);

    CGuiListItem* pItem = m_listContainer.GetSelectedItem();
    if (!pItem) {
        return;
    }

    int32_t nIndex = pItem->m_nEntryIndex;
    uint32_t nStyleId = m_aStyleEntries[nIndex]->m_nStyleId;
    CSWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
    pPlayer->m_aQuickStyles[m_nTargetSlot] = nStyleId;

    if (m_pOwner->GetHudRoot()->GetQuickStyleBar()) {
        m_pOwner->GetHudRoot()->GetQuickStyleBar()->RefreshSlots(0);
        uint32_t nTargetStyle;
        if (nIndex > 0) {
            nTargetStyle = m_aStyleEntries.GetRefAt(nIndex)->m_nStyleId;
        } else {
            nTargetStyle = pPlayer->GetActiveStyleId();
        }
        if (pPlayer->m_nCombatState != 0) {
            m_pOwner->GetHudRoot()->GetQuickStyleBar()->SelectSlot((uint8_t)m_nTargetSlot, 1);
        } else {
            pPlayer->m_nPendingStyleId = nTargetStyle;
        }
    }
}
