// Function: je_game_00592190
// Address:  0x00592190 (1019 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:26:37.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00592190
/*
 * Notes:
 * CPanelMGSpecialSelect::LoadWeapons() (from .\mgspecialselect.cpp) loads the mini-game special weapon table (mgweapons.2da), filters already-equipped slots, and populates both the available weapons listbox and the active equipped-slot widgets.
 * 
 * Object layout and key offsets:
 * - CPanelMGSpecialSelect::m_lbWeapons at +0xd00 (CGuiListBox); its prototype control pointer m_pProto lives at +0x1224 (m_lbWeapons + 0x524) and supplies default item bounds (+0x4) and sub-control descriptors (+0xa8, +0x16c, +0x230).
 * - m_nNextEquippedSlot at +0x2ac0, m_arrItems (CAuroraArray<CGuiWeaponItem*>) at +0x2ac4, m_p2da (C2DA*) at +0x2ad0, and m_bArcadeMode flag at +0x2af8.
 * - CGameSettings holds m_aEquippedWeapons[3] at +0x198 and m_aArcadeWeapons[10] at +0x1a4.
 * 
 * Algorithm and side effects:
 * 1. Initializes a local CGuiRect from m_lbWeapons.m_pProto->m_rect, constructs a local CExoString for icon names, resets m_nNextEquippedSlot to 0, and allocates m_p2da = new C2DA("mgweapons", 0). If allocation or Load2DArray() fails, logs an error at line 0x162 and cleans up.
 * 2. Selects the 10-slot weapon ID list: in arcade mode uses g_pApp->m_pSettings->m_aArcadeWeapons; in campaign mode queries the player creature's unlocked mini-game weapons into aCampaignWeapons[10] (or logs an error at line 0x11f and fills all 10 entries with -1 if no campaign/player exists).
 * 3. Loops i = 0..9 while pWeaponIds[i] != -1: tests whether the weapon ID is currently equipped in the 3 global slots (+0x198..+0x1a0), requiring an additional campaign-slot check when not in arcade mode.
 * 4. Reads the localized weapon name StrRef (column 0x10) and icon string (column 0x12) from mgweapons.2da. Un-equipped weapons allocate a 0x514-byte CGuiWeaponItem, initialize it from pProto, set text/rect/focus callback/dual icons/userData, and append to m_arrItems via bounds-checked CAuroraArray::Add (exobase.h line 0x77c). Equipped weapons call AssignEquippedSlot when m_nNextEquippedSlot != -1.
 * 5. Commits m_arrItems to m_lbWeapons via SetItems and destroys the local CExoString.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - Declaring nStrRef before new C2DA places the new temp in [esp+0x14] and the by-value CResRef esp-save in [esp+0x10] ([esp+0x24] under push+sub).
 * - Inline GetObjectMgr()/GetSettings() getters, a separate CPlayerCreature* local before GetMiniGameWeapons, and inline CGuiWeaponItem::SetUserData align every scratch register across all 296 instructions with zero stack delta.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
    void LogError(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    int m_nPad00;
    int m_nPad04;
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const CExoString& rhs);
    ~CExoString();
};

class CResRef {
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;

    CResRef(const char* pszSource);
};

class C2DATableBase {
public:
    virtual ~C2DATableBase();
    virtual void VFunc04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class C2DA {
public:
    virtual ~C2DA();

    int m_nPad04[6];
    C2DATableBase m_table;
    int m_nPad20[25];

    C2DA(CResRef resRef, int bFlag);
    int Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiRect() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiText {
public:
    int m_nPad00[13];

    void SetStrRef(int nStrRef);
};

typedef void (__cdecl *GuiCallbackFn)(void*, void*);

class CGuiWeaponItem {
public:
    virtual ~CGuiWeaponItem();
    virtual void SetRect(const CGuiRect* pRect);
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
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void InitItem(void* pSub230, void* pSubA8, void* pSub16C, int nWidth, int nHeight, int nFlag);

    int m_nPad04[18];
    int m_nUserData;
    int m_nPad50[143];
    CGuiText m_text;
    int m_nPad2C0[149];

    CGuiWeaponItem();

    void RegisterEventCallback(int nEvent, void* pTarget, GuiCallbackFn pFn);
    void SetIcons(CExoString sIcon1, CExoString sIcon2, int nFlag);
    void SetUserData(int nVal) { m_nUserData = nVal; }
};

template <typename T>
class CAuroraArray {
public:
    int m_nCount;
    int m_nCapacity;
    T* m_pElements;

    void Allocate(int nNewCap);

    void Add(T elem) {
        if (m_nCount > m_nCapacity) {
            g_pExoBase->m_pExoDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 0x10);
        }
        m_pElements[m_nCount++] = elem;
    }
};

class CGuiListBoxProto {
public:
    int m_nPad00;
    CGuiRect m_rect;
    int m_nPad14[37];
    int m_subA8;
    int m_nPadAC[48];
    int m_sub16C;
    int m_nPad170[48];
    int m_sub230;
};

class CGuiListBox {
public:
    int m_nPad00[329];
    CGuiListBoxProto* m_pProto;

    void SetItems(CAuroraArray<CGuiWeaponItem*>* pItems, int nArg1, int nArg2, int nArg3, int nArg4);
};

class CPlayerCreature {
public:
    void GetMiniGameWeapons(int* pOutWeapons);
};

class CObjectManager {
public:
    CPlayerCreature* GetPlayerCreature();
};

class CGameSettings {
public:
    int m_nPad00[102];
    int m_aEquippedWeapons[3];
    int m_aArcadeWeapons[10];
};

class CAppGlobal {
public:
    int m_nPad00[40];
    CObjectManager* m_pObjectMgr;
    int m_nPadA4[5];
    CGameSettings* m_pSettings;
    CObjectManager* GetObjectMgr() const { return m_pObjectMgr; }
    CGameSettings* GetSettings() const { return m_pSettings; }
};

extern CAppGlobal* g_pApp;
extern void __cdecl OnWeaponFocus(void* pPanel, void* pData);

class CPanelMGSpecialSelect {
public:
    int m_nPad00[832];
    CGuiListBox m_lbWeapons;
    int m_nPad1228[1574];
    int m_nNextEquippedSlot;
    CAuroraArray<CGuiWeaponItem*> m_arrItems;
    C2DA* m_p2da;
    int m_nPad2AD4[9];
    unsigned char m_bArcadeMode;

    void LoadWeapons();
    void AssignEquippedSlot(int nSlot, int nStrRef, CExoString sIcon, int nWeaponId);
};

void CPanelMGSpecialSelect::LoadWeapons() {
    CGuiRect rectItem;
    CExoString sIconName;

    CGuiListBoxProto* pProto = m_lbWeapons.m_pProto;
    rectItem = pProto->m_rect;

    int nStrRef;
    m_nNextEquippedSlot = 0;
    m_p2da = new C2DA("mgweapons", 0);

    if (m_p2da != 0 && m_p2da->Load2DArray()) {
        int aCampaignWeapons[10];
        int* pWeaponIds;

        if (m_bArcadeMode != 0) {
            pWeaponIds = g_pApp->GetSettings()->m_aArcadeWeapons;
        } else {
            if (g_pApp->GetObjectMgr() != 0 && g_pApp->GetObjectMgr()->GetPlayerCreature() != 0) {
                CPlayerCreature* pPlayer = g_pApp->GetObjectMgr()->GetPlayerCreature();
                pPlayer->GetMiniGameWeapons(aCampaignWeapons);
            } else {
                g_pExoBase->m_pExoDebug->LogError(0x11f, ".\\mgspecialselect.cpp", "CPanelMGSpecialSelect::LoadWeapons(): No campaign, no player creature, no service.");
                for (int k = 0; k < 10; ++k) {
                    aCampaignWeapons[k] = -1;
                }
            }
            pWeaponIds = aCampaignWeapons;
        }

        for (int i = 0; i < 10 && pWeaponIds[i] != -1; ++i) {
            int bEquipped = 0;
            for (int j = 0; j < 3 && !bEquipped; ++j) {
                bEquipped = (pWeaponIds[i] == g_pApp->GetSettings()->m_aEquippedWeapons[j]);
                if (!m_bArcadeMode && bEquipped) {
                    bEquipped = 0;
                    for (int k = 0; !bEquipped && k < 3; ++k) {
                        if (aCampaignWeapons[k] == pWeaponIds[i]) {
                            bEquipped = 1;
                        }
                    }
                }
            }

            m_p2da->GetINTEntry(pWeaponIds[i], 0x10, &nStrRef);
            m_p2da->m_table.GetCExoStringEntry(pWeaponIds[i], 0x12, &sIconName);

            if (!bEquipped) {
                CGuiWeaponItem* pItem = new CGuiWeaponItem();
                pItem->InitItem(&pProto->m_sub230, &pProto->m_subA8, &pProto->m_sub16C, rectItem.m_nWidth, rectItem.m_nHeight, 0);
                pItem->m_text.SetStrRef(nStrRef);
                pItem->SetRect(&rectItem);
                pItem->RegisterEventCallback(0x1d, this, OnWeaponFocus);
                pItem->SetIcons(sIconName, sIconName, 0);
                pItem->SetUserData(pWeaponIds[i]);
                m_arrItems.Add(pItem);
            } else if (m_nNextEquippedSlot != -1) {
                AssignEquippedSlot(m_nNextEquippedSlot, nStrRef, sIconName, pWeaponIds[i]);
            }
        }

        m_lbWeapons.SetItems(&m_arrItems, 0, 0, 0, 1);
    } else {
        g_pExoBase->m_pExoDebug->LogError(0x162, ".\\mgspecialselect.cpp", "CPanelMGSpecialSelect::LoadWeapons(): Couldn't open and load mgweapons.2da");
    }
}
