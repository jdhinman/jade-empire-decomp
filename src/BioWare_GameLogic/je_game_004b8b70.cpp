// Function: je_game_004b8b70
// Address:  0x004b8b70 (607 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:57.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8b70
/*
 * Notes:
 * Purpose: Preloads/requests visual attachment resources for a creature (CGameCreature) from a rules-driven appearance/equipment table indexed by nEntryIndex. First verifies via virtual slot 51 (vtable+0xCC, GetVisualModel) that the creature has a valid visual model and that either attach point 0xFE or 0xFF is present via virtual slot 3 (vtable+0x0C, HasAttachPoint); otherwise returns 0 early without constructing local strings. Struct offsets: CGameApp+0xAC -> CRulesData* m_pRules (accessed via inline GetRules()); CRulesData+0x0C -> CAppearanceTable* m_pTable; CAppearanceTable+0x4C -> CAppearanceEntry* m_pEntries (stride 0xBC / 188 bytes). Each CAppearanceEntry holds 16-byte CResRef fields at +0x50 (secondary/required resref), +0x9C (primary resref), and +0xAC (follow-up resref), each converted via CResRef::GetResRefStr (je_res_00654ea0). CGameCreature+0x674 (m_nEquipState) is cleared to 0 whenever the primary resref at +0x9C is non-empty and its prefixed path is submitted to g_pResourceManager->RequestResource (je_res_00656c80). ABI & codegen rationale: __thiscall member function with 1 stack arg (ret 0x4), 0x30-byte local frame holding four 12-byte CStringEx objects (sResourcePath at -0x3C, sPrimary at -0x30, sSecondary at -0x24, and a shared operator+ return temporary at -0x18) under MSVC /EHsc SEH unwinding (states 0..4). Using the inline getter g_pGameApp->GetRules() reproduces exact MSVC 2003 /O2 /G7 register allocation (eax reuse for [eax+0xAC], shift-add multiplication for 0xBC*idx in esi) and 155/155 instruction match. Edge cases: returns 0 if the visual model or both attach points 0xFE/0xFF are missing, or if the entry's +0x50 resref string is empty (even if +0x9C already triggered a resource request and zeroed m_nEquipState); returns 1 once +0x50 is non-empty regardless of whether +0xAC is empty.
 */

#include "je_common.h"

class CStringEx {
public:
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    CStringEx(const char* szText);
    ~CStringEx();
    CStringEx& operator=(const CStringEx& rhs);
    CStringEx& operator=(const char* szText);
    int operator!=(const char* szText) const;
    CStringEx operator+(const CStringEx& rhs) const;
};

struct CResRefEx {
    char m_resRef[16];
    const char* GetResRefStr();
};

struct CAppearanceEntry {
    uint8_t m_pad00[0x50];
    CResRefEx m_resRef50;
    uint8_t m_pad60[0x3C];
    CResRefEx m_resRef9C;
    CResRefEx m_resRefAC;
};

struct CAppearanceTable {
    uint8_t m_pad00[0x4C];
    CAppearanceEntry* m_pEntries;
};

struct CRulesData {
    uint8_t m_pad00[0x0C];
    CAppearanceTable* m_pTable;
};

struct CGameApp {
    uint8_t m_pad00[0xAC];
    CRulesData* m_pRules;
    CRulesData* GetRules() { return m_pRules; }

};

extern CGameApp* g_pGameApp;

class CResourceManager {
public:
    void RequestResource(const CStringEx& sPath);
};
extern CResourceManager* g_pResourceManager;

class CVisualModel {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual int HasAttachPoint(int nPointId);
};

class CGameCreature {
public:
    uint8_t m_pad04[0x670];
    int32_t m_nEquipState;

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual CVisualModel* GetVisualModel();

    int sub_004b8b70(int nEntryIndex);
};

int CGameCreature::sub_004b8b70(int nEntryIndex) {
    if (GetVisualModel() && (GetVisualModel()->HasAttachPoint(0xFE) || GetVisualModel()->HasAttachPoint(0xFF))) {
        CStringEx sPrimary(g_pGameApp->GetRules()->m_pTable->m_pEntries[nEntryIndex].m_resRef9C.GetResRefStr());
        CStringEx sSecondary(g_pGameApp->GetRules()->m_pTable->m_pEntries[nEntryIndex].m_resRef50.GetResRefStr());
        CStringEx sResourcePath("prefix1");

        if (sPrimary != "") {
            sResourcePath = sResourcePath + sPrimary;
            g_pResourceManager->RequestResource(sResourcePath);
            m_nEquipState = 0;
        }

        if (sSecondary != "") {
            sPrimary = g_pGameApp->GetRules()->m_pTable->m_pEntries[nEntryIndex].m_resRefAC.GetResRefStr();
            if (sPrimary != "") {
                sResourcePath = "prefix2";
                sResourcePath = sResourcePath + sPrimary;
                g_pResourceManager->RequestResource(sResourcePath);
            }
            return 1;
        }
    }
    return 0;
}
