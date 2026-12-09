// Function: je_crt_0057cf80
// Address:  0x0057cf80 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:17:42.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057cf80
/*
 * Notes:
 * CGuiStylesPanel::AssignQuickStyle (VA 0x0057cf80, Engine_Runtime_CRT.cpp) binds the currently selected martial style in the Jade Empire styles screen to a player quick-style slot, immediately switching or queuing the active combat style if the replaced slot was currently active, and refreshes both the panel icons and the HUD quick-style bar.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiStylesPanel instance.
 * - nQuickSlot ([esp+4]): uint8_t target quick-slot index into CSWSCreature::m_aQuickStyles.
 * - CGuiStylesPanel +0x0028 (CGuiScreenOwner* m_pOwner), +0x16DE (int16_t m_nSelectedStyleIndex), +0x390C (CStyleEntryList m_aStyleEntries: count at +0x0, capacity at +0x4, SStyleListEntry** at +0x8).
 * - CSWSCreature: +0x588 (int32_t m_nCombatState), +0x810 (uint32_t m_aQuickStyles[10]), +0x838 (uint32_t m_nPendingStyleId); vtable +0x11C GetActiveStyleId(), +0x128 SetActiveStyle(id, 0, 1), +0x138 CanSwitchToStyle(id, 1); helper HasCombatCondition(0x54) at 0x004b81f0.
 * - CGuiHudRoot +0x6C (CGuiQuickStyleBar* m_pQuickStyleBar), vtable +0x68 RefreshSlots(int32_t).
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the player creature via g_pAppManager->m_pServerExoApp->GetPlayerCreature (0x00424700).
 * 2. Bounds-checks m_nSelectedStyleIndex against m_aStyleEntries.m_nCount (calling CExoDebug::Assert at "../commoninclude\\exobase.h" line 0x72B on out-of-range) and reads SStyleListEntry::m_nStyleId.
 * 3. If the target quick-slot holds the creature's active style, switches immediately via SetActiveStyle when in combat, allowed by CanSwitchToStyle, and not blocked by condition 0x54; otherwise stores m_nPendingStyleId.
 * 4. Writes the new style ID into m_aQuickStyles[nQuickSlot], calls RefreshQuickSlotIcons (0x0057cc40), and tail-calls RefreshSlots(1) on the HUD quick-style bar if present.
 * 
 * Compiler Codegen Notes:
 * Using the inline getter CGuiHudRoot::GetQuickStyleBar() eliminates an extra mov ecx, eax on the virtual tail call (mov ecx, [eax+0x6c]; mov eax, [ecx]; ... jmp [eax+0x68]), producing an exact 80/80 instruction match.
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

struct SStyleListEntry {
    uint32_t m_nStyleId;
};

struct CStyleEntryList {
    int32_t m_nCount;
    int32_t m_nCapacity;
    SStyleListEntry** m_ppData;

    SStyleListEntry* operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_ppData[nIndex];
    }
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
    virtual void V72(); virtual void V73();
    virtual void SetActiveStyle(uint32_t nStyleId, int32_t nArg2, int32_t bImmediate);
    virtual void V75(); virtual void V76(); virtual void V77();
    virtual int32_t CanSwitchToStyle(uint32_t nStyleId, int32_t bCheckState);

    uint8_t m_pad04[0x584];
    int32_t m_nCombatState;
    uint8_t m_pad58C[0x284];
    uint32_t m_aQuickStyles[10];
    uint32_t m_nPendingStyleId;

    int32_t HasCombatCondition(int32_t nConditionId);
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
};

class CGuiHudRoot {
public:
    uint8_t m_pad00[0x6C];
    CGuiQuickStyleBar* m_pQuickStyleBar;

    CGuiQuickStyleBar* GetQuickStyleBar() { return m_pQuickStyleBar; }
};

class CGuiScreenOwner {
public:
    virtual CGuiHudRoot* GetHudRoot();
};

class CGuiStylesPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiScreenOwner* m_pOwner;
    uint8_t m_pad2C[0x16B2];
    int16_t m_nSelectedStyleIndex;
    uint8_t m_pad16E0[0x222C];
    CStyleEntryList m_aStyleEntries;

    void RefreshQuickSlotIcons();
    void AssignQuickStyle(uint8_t nQuickSlot);
};

void CGuiStylesPanel::AssignQuickStyle(uint8_t nQuickSlot) {
    int32_t nIndex = m_nSelectedStyleIndex;
    CSWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
    if (pPlayer) {
        SStyleListEntry* pEntry = m_aStyleEntries[nIndex];
        uint32_t& rSlot = pPlayer->m_aQuickStyles[nQuickSlot];
        if (rSlot == pPlayer->GetActiveStyleId()) {
            if (pPlayer->m_nCombatState != 0 &&
                pPlayer->CanSwitchToStyle(pEntry->m_nStyleId, 1) &&
                !pPlayer->HasCombatCondition(0x54)) {
                pPlayer->SetActiveStyle(pEntry->m_nStyleId, 0, 1);
            } else {
                pPlayer->m_nPendingStyleId = pEntry->m_nStyleId;
            }
        }
        rSlot = pEntry->m_nStyleId;
    }

    RefreshQuickSlotIcons();
    if (m_pOwner->GetHudRoot()->GetQuickStyleBar()) {
        m_pOwner->GetHudRoot()->GetQuickStyleBar()->RefreshSlots(1);
    }
}
