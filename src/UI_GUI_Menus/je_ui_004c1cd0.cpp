// Function: je_ui_004c1cd0
// Address:  0x004c1cd0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:16:10.249Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004c1cd0
/*
 * Notes:
 * CStyleMenuPanel::OnStyleSelectionChanged (VA 0x004c1cd0, 96 bytes, UI_GUI_Menus.cpp) checks whether the currently selected martial style in the UI panel is learned by the player creature and, if so, tail-calls CStyleMenuPanel::RefreshStylePanel (VA 0x004bc540) to update the style panel display.
 * 
 * Parameters and object layout:
 * - this (ECX): CStyleMenuPanel* instance. Vtable slot 71 (offset +0x11C) is virtual uint32_t GetSelectedStyleIndex().
 * - g_pClientExoApp (at 0x0076c924): global CClientExoApp* -> m_pGameManager (+0xAC) -> m_pPlayerCreature (+0x0C) -> embedded CStyleStorage at +0x4C.
 * - CStyleStorage layout: { CStyleSlot* m_pStyleSlots (+0x00), uint32_t m_nStyleSlotCount (+0x04) }.
 * - CStyleSlot (188 bytes / 0xBC bytes): { CStyleData* m_pStyle (+0x00), ... }.
 * - CStyleData: { int m_nStyleId (+0x00), int m_nStyleLevel (+0x04) }.
 * - g_pExoBase (at 0x0076c588): global CExoBase* holding CExoDebug* m_pDebug at +0x08.
 * 
 * Algorithm and side effects:
 * 1. Resolves the player creature's CStyleStorage pointer via g_pClientExoApp->m_pGameManager->m_pPlayerCreature->m_StyleStorage.
 * 2. Calls virtual GetSelectedStyleIndex() (vtable +0x11C) on this.
 * 3. Inlines CStyleStorage::IsStyleLearned: validates nStyleIndex < m_nStyleSlotCount (unsigned comparison, jae) and checks that m_pStyleSlots[nStyleIndex].m_pStyle is non-null. If either fails, returns immediately without refreshing.
 * 4. Asserts pStyle->m_nStyleLevel > 0 via g_pExoBase->m_pDebug->Assert (VA 0x006531f0) referencing c:\backup\bioware\jadepc\warriors\cstylestorage.h line 0x251 (593).
 * 5. Restores callee-saved registers and tail-jumps to RefreshStylePanel (VA 0x004bc540).
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - The 188-byte CStyleSlot stride is strength-reduced to lea ecx, [eax+eax*2]; shl ecx, 4; sub ecx, eax; mov eax, [edx+ecx*4] ((3*i*16 - i)*4 = 188*i).
 * - Because RefreshStylePanel is a void __thiscall with zero stack arguments at the end of the function, MSVC applies sibling tail-call optimization (pop edi; pop esi; jmp 0x004bc540).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    int m_nReserved0;
    int m_nReserved4;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CStyleData {
    int m_nStyleId;
    int m_nStyleLevel;
};

struct CStyleSlot {
    CStyleData* m_pStyle;
    uint8_t m_pad04[0xb8];
};

struct CStyleStorage {
    CStyleSlot* m_pStyleSlots;
    uint32_t m_nStyleSlotCount;

    int IsStyleLearned(uint32_t nStyleIndex)
    {
        if (nStyleIndex < m_nStyleSlotCount) {
            CStyleData* pStyle = m_pStyleSlots[nStyleIndex].m_pStyle;
            if (pStyle != 0) {
                if (pStyle->m_nStyleLevel <= 0) {
                    g_pExoBase->m_pDebug->Assert(
                        0x251,
                        "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.h",
                        0);
                }
                return 1;
            }
        }
        return 0;
    }
};

struct CGameCreature {
    uint8_t m_pad00[0x4c];
    CStyleStorage m_StyleStorage;
};

struct CGameManager {
    uint8_t m_pad00[0xc];
    CGameCreature* m_pPlayerCreature;
};

struct CClientExoApp {
    uint8_t m_pad00[0xac];
    CGameManager* m_pGameManager;
};

extern CClientExoApp* g_pClientExoApp;

class CStyleMenuPanel {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69(); virtual void VFunc70();
    virtual uint32_t GetSelectedStyleIndex();

    void RefreshStylePanel();
    void OnStyleSelectionChanged();
};

void CStyleMenuPanel::OnStyleSelectionChanged()
{
    CStyleStorage* pStorage = &g_pClientExoApp->m_pGameManager->m_pPlayerCreature->m_StyleStorage;
    if (pStorage->IsStyleLearned(GetSelectedStyleIndex())) {
        RefreshStylePanel();
    }
}
