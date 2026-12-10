// Function: je_game_0049c020
// Address:  0x0049c020 (839 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:47:24.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049c020
/*
 * Notes:
 * Subsystem & Role:
 * CVirtualMachineCommands::ExecuteCommandMGConfirmation (0x0049c020, 839 bytes) implements the NWScript VM command handler that pops mini-game confirmation arguments from the script stack, reads the confirmation prompt string reference and background image ResRef from mggroupdata.2da, and presents the mini-game confirmation UI dialog.
 * 
 * Parameters & Key Structures:
 * - int32_t nCommandId, int32_t nParameters: Standard NWScript command handler arguments (stack cleanup ret 0x8).
 * - CVirtualMachine (g_pGameApp->m_pVirtualMachine at +0x9c): provides StackPopInteger and StackPopString.
 * - C2DA (0x84 bytes, virtual destructor): constructed via new C2DA("mggroupdata", 0) with a 16-byte CResRef passed by value, loaded via Load2DArray(), queried via GetIntEntry("Message") and GetStringEntry("Image"), then deleted via virtual deleting destructor.
 * - CGuiManager (g_pGameApp->m_pGuiManager at +0xb4): m_pActivePanel (+0x50), CloseActivePanel(), OpenPanel(id, flag), GetPanel(id).
 * - CGuiPanel: m_YesButton (+0x550) and m_NoButton (+0x814) with SetStrRef(0x6f58) and SetStrRef(0x1abb4), plus SetBackgroundImage(const CResRef&), SetMessageStrRef(int32_t), SetScript(CResRef by value), and SetConfirmParams(int32_t, const CExoString&, const CExoString&).
 * 
 * Algorithm & Side Effects:
 * 1. Pops nGroupRow (int32_t) and three strings (sParam1, sParam2, sScript) from the VM stack; if any pop fails, sets nResult = -100 (VM stack underflow error) and jumps to shared cleanup.
 * 2. Allocates and loads mggroupdata.2da, reading row nGroupRow columns "Message" (int32_t STRREF) and "Image" (CExoString ResRef). Emits debug assertions at .\vmachinecommands.cpp lines 0x7178 or 0x717e if lookup or loading fails, then deletes the C2DA instance.
 * 3. Closes any currently active GUI panel, opens background panel 0x55 and assigns its image from sImage, then opens confirmation panel 0x7, sets its prompt STRREF, Yes/No button STRREFs, confirmation script ResRef, and callback parameters, and returns 0.
 * 
 * Edge Cases & Codegen Details:
 * - Uses a 7-state MSVC 7.1 C++ EH frame (sub esp, 0x60) including compiler-generated conditional destruction bitmask flags (ebx = 1 / 3, tested via bl & 2 and bl & 1) for the short-circuiting CExoString("Message") and CExoString("Image") temporaries inside the || condition.
 * - Implicit CResRef conversion on new C2DA("mggroupdata", 0) constructs the 16-byte CResRef directly in the outgoing stack parameter slot (sub esp, 0x10; mov ecx, esp), and a single unified return nResult merges all four CExoString destructors into one shared epilogue for an exact 221/221 match.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nReserved;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResRef {
    char m_szName[16];

    CResRef(const char* szName);
    CResRef(const CExoString& sName);
};

class C2DA {
public:
    unsigned char m_pad04[0x80];

    C2DA(CResRef resRef, int32_t bFlag);
    virtual ~C2DA();

    int32_t Load2DArray();
    int32_t GetIntEntry(int32_t nRow, const CExoString& sCol, int32_t* pOut);
    int32_t GetStringEntry(int32_t nRow, const CExoString& sCol, CExoString* pOut);
};

struct CExoDebug {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CVirtualMachine {
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPopString(CExoString* pOut);
};

struct CGuiButton {
    void SetStrRef(int32_t nStrRef);
};

struct CGuiPanel {
    unsigned char m_pad00[0x550];
    CGuiButton m_YesButton; // +0x550
    unsigned char m_pad551[0x2c3];
    CGuiButton m_NoButton;  // +0x814

    void SetBackgroundImage(const CResRef& resImage);
    void SetMessageStrRef(int32_t nStrRef);
    void SetScript(CResRef resScript);
    void SetConfirmParams(int32_t nGroupRow, const CExoString& sParam1, const CExoString& sParam2);
};

struct CGuiManager {
    unsigned char m_pad00[0x50];
    void* m_pActivePanel; // +0x50

    void CloseActivePanel();
    void OpenPanel(int32_t nPanelId, int32_t nParam);
    CGuiPanel* GetPanel(int32_t nPanelId);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;         // +0xb4
};

extern CGameApp* g_pGameApp;

class CVirtualMachineCommands {
public:
    int32_t ExecuteCommandMGConfirmation(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::ExecuteCommandMGConfirmation(int32_t nCommandId, int32_t nParameters) {
    int32_t nGroupRow;
    int32_t nStrRef = 0;
    CExoString sParam1;
    CExoString sParam2;
    CExoString sScript;
    CExoString sImage;

    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int32_t nResult;
    if (pVM->StackPopInteger(&nGroupRow) &&
        pVM->StackPopString(&sParam1) &&
        pVM->StackPopString(&sParam2) &&
        pVM->StackPopString(&sScript)) {
        C2DA* p2DA = new C2DA("mggroupdata", 0);
        if (p2DA && p2DA->Load2DArray()) {
            if (!p2DA->GetIntEntry(nGroupRow, "Message", &nStrRef) ||
                !p2DA->GetStringEntry(nGroupRow, "Image", &sImage)) {
                g_pExoBase->m_pDebug->AssertFail(
                    0x7178,
                    ".\\vmachinecommands.cpp",
                    "CVirtualMachineCommands::ExecuteCommandMGConfirmation(): Could not read STRREF of image ResRef from mggroupdata.2da"
                );
            }
        } else {
            g_pExoBase->m_pDebug->AssertFail(
                0x717e,
                ".\\vmachinecommands.cpp",
                "CVirtualMachineCommands::ExecuteCommandMGConfirmation(): Could not open and load mggroupdata.2da"
            );
        }

        if (p2DA) {
            delete p2DA;
        }

        if (g_pGameApp->m_pGuiManager->m_pActivePanel) {
            g_pGameApp->m_pGuiManager->CloseActivePanel();
        }

        g_pGameApp->m_pGuiManager->OpenPanel(0x55, 0);
        CGuiPanel* pBgPanel = g_pGameApp->m_pGuiManager->GetPanel(0x55);
        pBgPanel->SetBackgroundImage(sImage);

        g_pGameApp->m_pGuiManager->OpenPanel(0x7, 0);
        CGuiPanel* pConfirm = g_pGameApp->m_pGuiManager->GetPanel(0x7);
        pConfirm->SetMessageStrRef(nStrRef);
        pConfirm->m_YesButton.SetStrRef(0x6f58);
        pConfirm->m_NoButton.SetStrRef(0x1abb4);
        pConfirm->SetScript(sScript);
        pConfirm->SetConfirmParams(nGroupRow, sParam1, sParam2);

        nResult = 0;
    } else {
        nResult = -100;
    }

    return nResult;
}
