// Function: je_crt_00502d00
// Address:  0x00502d00 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:46:02.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502d00
/*
 * Notes:
 * Subsystem & Role: Aurora creature appearance/model lookup helper (CAppearanceHelper::ResolveModelName) that queries the appearance 2DA table for a creature's model name and substitutes the equipped item's model when the 2DA entry is the "OmenBase" placeholder.
 * 
 * Parameters & Layout: __thiscall taking 3 stack arguments (ret 0xC): CCreature* pCreature, int32_t nColumn, and CExoStringEx* pOutString (12-byte Jade Empire CExoString). CCreature stores CAppearanceInfo* at +0x524 (with 2DA row index m_nRow at +0x28) and exposes GetInventory() at vtable +0xCC. CInventory::GetEquippedItem(0xFF) and CEquippedItem::GetModelName() are both at vtable +0x0C.
 * 
 * Algorithm & Side Effects:
 * Validates pCreature and pOutString, fetches the appearance C2DA via g_pRules->m_pRuleData->GetAppearance2DA(), reads m_pAppearanceInfo->m_nRow, and calls GetCExoStringEntry(nRow, nColumn, pOutString). If the resulting string equals "OmenBase", checks pCreature->GetInventory(); if present, assigns GetInventory()->GetEquippedItem(0xFF)->GetModelName() to *pOutString, otherwise assigns NULL. Returns 1 on success and 0 on any failed lookup or null guard.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) uses a 0x0C-byte stack slot for the implicit temporary CExoStringEx("OmenBase") (EH state 0 -> -1), shares a single return-0 tail for all outer guards, and duplicates the return-1 epilogue across the ternary assignment branches.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx(const char* szText);
    ~CExoStringEx();
    int32_t operator==(const CExoStringEx& other) const;
    CExoStringEx& operator=(const char* szText);
};

class CEquippedItem {
public:
    virtual void Unused0() = 0;
    virtual void Unused1() = 0;
    virtual void Unused2() = 0;
    virtual const char* GetModelName() = 0;
};

class CInventory {
public:
    virtual void Unused0() = 0;
    virtual void Unused1() = 0;
    virtual void Unused2() = 0;
    virtual CEquippedItem* GetEquippedItem(int32_t nSlot) = 0;
};

struct CAppearanceInfo {
    uint8_t m_pad00[0x28];
    int32_t m_nRow;
};

class CCreature {
public:
    virtual void Unused0() = 0;
    virtual void Unused1() = 0;
    virtual void Unused2() = 0;
    virtual void Unused3() = 0;
    virtual void Unused4() = 0;
    virtual void Unused5() = 0;
    virtual void Unused6() = 0;
    virtual void Unused7() = 0;
    virtual void Unused8() = 0;
    virtual void Unused9() = 0;
    virtual void Unused10() = 0;
    virtual void Unused11() = 0;
    virtual void Unused12() = 0;
    virtual void Unused13() = 0;
    virtual void Unused14() = 0;
    virtual void Unused15() = 0;
    virtual void Unused16() = 0;
    virtual void Unused17() = 0;
    virtual void Unused18() = 0;
    virtual void Unused19() = 0;
    virtual void Unused20() = 0;
    virtual void Unused21() = 0;
    virtual void Unused22() = 0;
    virtual void Unused23() = 0;
    virtual void Unused24() = 0;
    virtual void Unused25() = 0;
    virtual void Unused26() = 0;
    virtual void Unused27() = 0;
    virtual void Unused28() = 0;
    virtual void Unused29() = 0;
    virtual void Unused30() = 0;
    virtual void Unused31() = 0;
    virtual void Unused32() = 0;
    virtual void Unused33() = 0;
    virtual void Unused34() = 0;
    virtual void Unused35() = 0;
    virtual void Unused36() = 0;
    virtual void Unused37() = 0;
    virtual void Unused38() = 0;
    virtual void Unused39() = 0;
    virtual void Unused40() = 0;
    virtual void Unused41() = 0;
    virtual void Unused42() = 0;
    virtual void Unused43() = 0;
    virtual void Unused44() = 0;
    virtual void Unused45() = 0;
    virtual void Unused46() = 0;
    virtual void Unused47() = 0;
    virtual void Unused48() = 0;
    virtual void Unused49() = 0;
    virtual void Unused50() = 0;
    virtual CInventory* GetInventory() = 0;

    uint8_t m_pad04[0x520];
    CAppearanceInfo* m_pAppearanceInfo;
};

class C2DA {
public:
    int32_t GetCExoStringEntry(int32_t nRow, int32_t nColumn, CExoStringEx* pOut);
};

class CRuleData {
public:
    C2DA* GetAppearance2DA();
};

struct CRules {
    CRuleData* m_pRuleData;
};

extern CRules* g_pRules;

class CAppearanceHelper {
public:
    int32_t ResolveModelName(CCreature* pCreature, int32_t nColumn, CExoStringEx* pOutString);
};

int32_t CAppearanceHelper::ResolveModelName(CCreature* pCreature, int32_t nColumn, CExoStringEx* pOutString) {
    if (pCreature && pOutString) {
        C2DA* pTable = g_pRules->m_pRuleData->GetAppearance2DA();
        if (pTable && pCreature->m_pAppearanceInfo) {
            int32_t nRow = pCreature->m_pAppearanceInfo->m_nRow;
            if (pTable->GetCExoStringEntry(nRow, nColumn, pOutString)) {
                if (*pOutString == "OmenBase") {
                    *pOutString = pCreature->GetInventory() ? pCreature->GetInventory()->GetEquippedItem(0xff)->GetModelName() : (const char*)0;
                }
                return 1;
            }
        }
    }
    return 0;
}
