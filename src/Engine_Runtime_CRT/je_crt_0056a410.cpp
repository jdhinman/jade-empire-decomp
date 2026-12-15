// Function: je_crt_0056a410
// Address:  0x0056a410 (342 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:52:00.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056a410
/*
 * Notes:
 * Destructor for the main menu GUI screen (CGuiMainMenuScreen::~CGuiMainMenuScreen), invoked by its virtual scalar deleting destructor.
 * 
 * Subsystem & Layout:
 * Inherits from CGuiScreenBase (size 0xd4, with CGuiManager* m_pGuiManager at +0x28). Eight embedded child widgets follow contiguously: m_ctrlHeader (+0xd4, 0x1f0 bytes), m_panelMenu (+0x2c4, 0x54c bytes), five 0x1f0-byte controls (+0x810, +0xa00, +0xbf0, +0xde0, +0xfd0), and m_widgetFooter (+0x11c0).
 * 
 * Behavior & Side Effects:
 * 1. Installs the CGuiMainMenuScreen vtable and clears g_MainMenuItemList: if m_pElements is non-null, frees it with operator delete and zeroes m_pElements and m_nArraySize, then zeroes m_nNumElements.
 * 2. Constructs a 12-byte stack CExoString, formats "HD0:\\Data\\mmenu-a" via __cdecl varargs CExoString::Format, checks g_pResourceManager->GetArchiveStatus(&sArchivePath) == 3, and calls UnloadArchive if mounted.
 * 3. Dispatches m_pGuiManager->GetAudioController()->TriggerSoundEvent(0x6a) via vtable slot 0.
 * 4. Destroys the local CExoString, all eight member widgets in reverse order, and CGuiScreenBase.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) emits an SEH frame with unwind states 0..9 covering the base, eight members, destructor body, and stack CExoString. The chained call pushes 0x6a before invoking slot 0.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;

    CExoString();
    ~CExoString();
    void __cdecl Format(const char* szFormat, ...);
};

struct CExoArrayListVoid {
    int m_nNumElements;
    int m_nArraySize;
    void* m_pElements;
};

struct CResourceManager {
    int GetArchiveStatus(CExoString* pPath);
    void UnloadArchive(CExoString* pPath);
};

struct CGuiAudioController {
    void TriggerSoundEvent(int nEventId);
};

struct CGuiManager {
    virtual CGuiAudioController* GetAudioController();
};

class CGuiControlBase {
public:
    ~CGuiControlBase();
    unsigned char m_pad[0x1f0];
};

class CGuiPanelBase {
public:
    ~CGuiPanelBase();
    unsigned char m_pad[0x54c];
};

class CGuiWidgetBase {
public:
    ~CGuiWidgetBase();
    unsigned char m_pad[0x10];
};

class CGuiScreenBase {
public:
    virtual ~CGuiScreenBase();
    unsigned char m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2c[0xa8];
};

extern CExoArrayListVoid g_MainMenuItemList;
extern CResourceManager* g_pResourceManager;

class CGuiMainMenuScreen : public CGuiScreenBase {
public:
    virtual ~CGuiMainMenuScreen();

    CGuiControlBase m_ctrlHeader;
    CGuiPanelBase m_panelMenu;
    CGuiControlBase m_btnNewGame;
    CGuiControlBase m_btnLoadGame;
    CGuiControlBase m_btnOptions;
    CGuiControlBase m_btnCredits;
    CGuiControlBase m_btnQuit;
    CGuiWidgetBase m_widgetFooter;
};

CGuiMainMenuScreen::~CGuiMainMenuScreen() {
    if (g_MainMenuItemList.m_pElements != 0) {
        operator delete(g_MainMenuItemList.m_pElements);
        g_MainMenuItemList.m_pElements = 0;
        g_MainMenuItemList.m_nArraySize = 0;
    }
    g_MainMenuItemList.m_nNumElements = 0;

    CExoString sArchivePath;
    sArchivePath.Format("HD0:\\Data\\mmenu-a");
    if (g_pResourceManager->GetArchiveStatus(&sArchivePath) == 3) {
        g_pResourceManager->UnloadArchive(&sArchivePath);
    }

    m_pGuiManager->GetAudioController()->TriggerSoundEvent(0x6a);
}
