// Function: je_crt_005586a0
// Address:  0x005586a0 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:11:26.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005586a0
/*
 * Notes:
 * Event handler on the save/load GUI subpanel that responds to selection changes in its embedded CGuiListBox at offset +0xd4. On entry, it checks the second parameter (event tag/type) and returns immediately if it is neither 1 (standard click/confirm) nor the secondary global event marker address. When accepted, it constructs a temporary CExoString on the stack (guarded by SEH state 0) to trigger a UI click sound via the global audio manager with channel -1. It then queries the selected CSaveListItem from m_listD4 and invokes its virtual validation method at vtable offset +0x48. If valid, it copies the slot name string from item+0x4cc into panel+0x2ab4 and the slot description string from item+0x28c into panel+0x2ac0, sets the active selection flag byte at panel+0x2adc to 1, and invokes OnSlotSelected(pItem, pEventTag). Modders customizing the save/load screen can hook this handler to alter selection feedback or inspect save slot metadata.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CAudioManager {
public:
    void PlaySound(const CExoString& sSound, int32_t nChannel);
};

extern CAudioManager* g_pAudioManager;

class CSaveListItem {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual int32_t IsValid();

    uint8_t m_pad04[0x288];
    CExoString m_sDesc28C;
    uint8_t m_pad298[0x234];
    CExoString m_sName4CC;
};

class CGuiListBox {
public:
    CSaveListItem* GetSelectedItem();
    uint8_t m_pad00[0x10];
};

extern int32_t g_nSpecialEventTag;

class CGuiSaveLoadSubPanel {
public:
    uint8_t m_pad00[0xd4];
    CGuiListBox m_listD4;
    uint8_t m_padE4[0x29d0];
    CExoString m_sName2AB4;
    CExoString m_sDesc2AC0;
    uint8_t m_pad2ACC[0x10];
    uint8_t m_bHasSelection2ADC;

    void OnSlotSelected(CSaveListItem* pItem, void* pEventTag);
    void OnListEvent(int32_t nControlId, void* pEventTag);
};

void CGuiSaveLoadSubPanel::OnListEvent(int32_t nControlId, void* pEventTag) {
    if (pEventTag != (void*)1 && pEventTag != (void*)&g_nSpecialEventTag) {
        return;
    }
    g_pAudioManager->PlaySound("gui_click", -1);
    CSaveListItem* pItem = m_listD4.GetSelectedItem();
    if (pItem->IsValid()) {
        m_sName2AB4 = pItem->m_sName4CC;
        m_sDesc2AC0 = pItem->m_sDesc28C;
        m_bHasSelection2ADC = 1;
        OnSlotSelected(pItem, pEventTag);
    }
}
