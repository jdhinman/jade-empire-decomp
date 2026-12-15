// Function: je_ui_0046e6f0
// Address:  0x0046e6f0 (711 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:32:48.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046e6f0
/*
 * Notes:
 * Initializes a GUI menu registry entry (`CGuiMenuEntry`, in `UI_GUI_Menus.cpp`) from a 30-dword by-value descriptor (`CGuiMenuDescriptor`, 0x78 bytes on stack, `__thiscall`). Copies scalar menu metadata fields (offsets +0x04, +0x08, +0x1c, +0x30, +0x44..+0x4c, +0x60..+0x94) and assigns six 16-byte `CResRef` members (+0x0c layout, +0x20 background, +0x34 extra, +0x50 overlay, +0x9c sound, +0xac music) via `CResRef::operator=(const CResRef&)`. After populating entry fields, fetches 2DA table 0x4d from `g_pAppManager->m_pTwoDimArrays->Get2DA(0x4d)` and queries the integer column `"UseExcel"` for `desc.m_nMenuRow`. When both `m_pTwoDimArrays->m_bUseExcelData` (+0x10) and `bUseExcel` are non-zero, reads the `"Workbook"` string column into a local `CExoString`. Finally allocates a 0x20-byte `CGuiMenuData(m_nMenuRow, m_nCategory, m_nSubType)` via `operator new` and stores it at `this+0x00` (NULL on allocation failure). Key MSVC 7.1 codegen details: `CResRef::operator=` returns `CResRef` by value, creating an unnamed 16-byte stack temporary at `esp+0x14` that overlaps with the inner-scoped 12-byte `CExoString` column-name locals; caching `CTwoDimArrays*` in a local before the Excel check matches the exact `eax/ecx/edx` register allocation and 0x50-byte EH-guarded stack frame.
 */

struct CExoString {
    CExoString();
    CExoString(const char* pSource);
    ~CExoString();
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nStringLength;
};

struct CResRef {
    CResRef();
    CResRef operator=(const CResRef& rhs);
    char m_resRef[16];
};

struct C2DA {
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pValue);
};

struct CTwoDimArrays {
    C2DA* Get2DA(int nIndex);
    unsigned char m_pad00[0x10];
    int m_bUseExcelData;
};

struct CAppManager {
    CTwoDimArrays* m_pTwoDimArrays;
};

extern CAppManager* g_pAppManager;

struct CGuiMenuData {
    CGuiMenuData(int nMenuRow, int nCategory, int nSubType);
    unsigned char m_pad00[0x20];
};

struct CGuiMenuDescriptor {
    int m_nMenuRow;
    int m_nMenuType;
    int m_nParentMenu;
    const CResRef* m_pLayoutResRef;
    int m_nUnused04;
    int m_nBackgroundType;
    const CResRef* m_pBackgroundResRef;
    int m_nFlags07;
    int m_nFlags08;
    int m_nFlags09;
    const CResRef* m_pOverlayResRef;
    int m_nCategory;
    int m_nParam12;
    int m_nParam13;
    int m_nParam14;
    int m_nParam15;
    int m_nParam16;
    int m_nParam17;
    int m_nParam18;
    int m_nParam19;
    int m_nSubType;
    int m_nParam21;
    int m_nParam22;
    int m_nParam23;
    int m_nParam24;
    int m_nParam25;
    int m_nExtraType;
    const CResRef* m_pExtraResRef;
    const CResRef* m_pSoundResRef;
    const CResRef* m_pMusicResRef;
};

struct CGuiMenuEntry {
    CGuiMenuData* m_pMenuData;
    int m_nMenuType;
    int m_nParentMenu;
    CResRef m_resLayout;
    int m_nBackgroundType;
    CResRef m_resBackground;
    int m_nExtraType;
    CResRef m_resExtra;
    int m_nFlags07;
    int m_nFlags08;
    int m_nFlags09;
    CResRef m_resOverlay;
    int m_nCategory;
    int m_nParam12;
    int m_nParam13;
    int m_nParam14;
    int m_nParam15;
    int m_nParam16;
    int m_nParam17;
    int m_nParam18;
    int m_nParam19;
    int m_nParam21;
    int m_nParam22;
    int m_nParam23;
    int m_nParam24;
    int m_nParam25;
    int m_nReserved98;
    CResRef m_resSound;
    CResRef m_resMusic;

    void Initialize(CGuiMenuDescriptor desc);
};

void CGuiMenuEntry::Initialize(CGuiMenuDescriptor desc)
{
    CExoString sTemp1;
    CExoString sTemp2;
    CResRef resTemp;

    m_nMenuType = desc.m_nMenuType;
    m_nParentMenu = desc.m_nParentMenu;
    m_resLayout = *desc.m_pLayoutResRef;
    m_nBackgroundType = desc.m_nBackgroundType;
    m_resBackground = *desc.m_pBackgroundResRef;
    m_nExtraType = desc.m_nExtraType;
    m_resExtra = *desc.m_pExtraResRef;
    m_nFlags07 = desc.m_nFlags07;
    m_nFlags08 = desc.m_nFlags08;
    m_nFlags09 = desc.m_nFlags09;
    m_resOverlay = *desc.m_pOverlayResRef;

    m_nParam12 = desc.m_nParam12;
    m_nParam13 = desc.m_nParam13;
    m_nParam14 = desc.m_nParam14;
    m_nParam15 = desc.m_nParam15;
    m_nParam16 = desc.m_nParam16;
    m_nParam17 = desc.m_nParam17;
    m_nParam18 = desc.m_nParam18;
    m_nParam19 = desc.m_nParam19;
    m_nParam21 = desc.m_nParam21;
    m_nCategory = desc.m_nCategory;
    m_nParam22 = desc.m_nParam22;
    m_nParam23 = desc.m_nParam23;
    m_nParam24 = desc.m_nParam24;
    m_nParam25 = desc.m_nParam25;
    m_resSound = *desc.m_pSoundResRef;
    m_resMusic = *desc.m_pMusicResRef;

    C2DA* pMenu2DA = g_pAppManager->m_pTwoDimArrays->Get2DA(0x4d);
    CExoString sWorkbook;
    int bUseExcel = 0;
    {
        CExoString sColUseExcel("UseExcel");
        pMenu2DA->GetINTEntry(desc.m_nMenuRow, sColUseExcel, &bUseExcel);
    }
    CTwoDimArrays* pArrays = g_pAppManager->m_pTwoDimArrays;
    if (pArrays->m_bUseExcelData && bUseExcel) {
        CExoString sColWorkbook("Workbook");
        pMenu2DA->GetCExoStringEntry(desc.m_nMenuRow, sColWorkbook, &sWorkbook);
    }
    m_pMenuData = new CGuiMenuData(desc.m_nMenuRow, desc.m_nCategory, desc.m_nSubType);
}
