// Function: je_crt_00540c20
// Address:  0x00540c20 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:28:53.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00540c20
/*
 * Notes:
 * CGuiQuickBarHandler::SelectQuickStyle equips the combat style bound to a quick-bar slot (0..9) on the active player creature when the player is not blocked by restricting status effects.
 * 
 * Parameters: unsigned char nSlotIndex (quick-bar slot index, validated < 10) and int nUnused (unused callback parameter, ret 0x8).
 * 
 * Key fields on CPlayerCreature: m_aQuickStyles[10] (offset +0x810..+0x834) and m_nActiveStyleId (+0x838).
 * 
 * Algorithm: returns immediately if nSlotIndex >= 10. Queries g_pAppManager->m_pClientExoApp->GetPlayerCreature() (m_pClientExoApp at +0xA0); if null, returns. Reads nStyleId = pPlayer->m_aQuickStyles[nSlotIndex] and writes it into pPlayer->m_nActiveStyleId. If nStyleId != -1, checks that pPlayer->HasStatusEffect(29) == 0 and pPlayer->HasStatusEffect(54) == 0; when neither blocking status is active, invokes virtual pPlayer->EquipStyle(nStyleId, 0, 1) (vtable offset +0x128).
 * 
 * Under MSVC 7.1 /O2, shrink-wrapping esi and edi inside successive guards and reusing eax (known zero after the second HasStatusEffect test) as the second EquipStyle argument matches all 37 instructions with zero stack delta.
 */

class CPlayerCreature {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124();
    virtual void EquipStyle(int nStyleId, int nArg1, int bImmediate);

    int m_nPad4[515];
    int m_aQuickStyles[10];
    int m_nActiveStyleId;

    int HasStatusEffect(int nStatusId);
};

class CClientExoApp {
public:
    CPlayerCreature* GetPlayerCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiQuickBarHandler {
public:
    void SelectQuickStyle(unsigned char nSlotIndex, int nUnused);
};

void CGuiQuickBarHandler::SelectQuickStyle(unsigned char nSlotIndex, int nUnused) {
    if (nSlotIndex < 10) {
        CPlayerCreature* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
        if (pPlayer != 0) {
            int nStyleId = pPlayer->m_aQuickStyles[nSlotIndex];
            pPlayer->m_nActiveStyleId = nStyleId;
            if (nStyleId != -1) {
                if (pPlayer->HasStatusEffect(29) == 0 && pPlayer->HasStatusEffect(54) == 0) {
                    pPlayer->EquipStyle(nStyleId, 0, 1);
                }
            }
        }
    }
}
