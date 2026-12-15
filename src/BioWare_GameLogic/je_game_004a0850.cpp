// Function: je_game_004a0850
// Address:  0x004a0850 (467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:07:36.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004a0850
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandShowSpecialScreen(int nCommandId, int nParameters) is an NWScript command handler that pops a resource name string from the VM stack, configures GUI screen 0x41, switches input mode, and queues an application event.
 * 
 * Key structures and offsets:
 * - CAppManager: m_pVirtualMachine at +0x9c, m_pGuiManager at +0xb4 (accessed via inline GetGuiManager()), and QueueEvent(CAppEvent*, int).
 * - CGuiScreen (screen ID 0x41): m_nScreenId at +0x1098, m_nScreenParam at +0x109c, CResRef m_resResource at +0x10a0 (16 B).
 * - CAppEvent (0x6c / 108 B, heap-allocated via operator new): m_nType (+0x00 = 1), m_nParam1 (+0x04, initialized to -1 then overwritten with m_nScreenId), m_nParam2 (+0x08 = -1), m_nParam3 (+0x0c = 0), m_nParam4..7 (+0x10..+0x1c = -1, 0, 0, 0), byte m_bFlag (+0x20 = 0), m_nParam8 (+0x60, initialized to -1 then overwritten with m_nScreenParam), m_nParam9..10 (+0x64..+0x68 = 0).
 * 
 * Algorithm: pops CExoString sResName from the VM stack, returning -100 on failure. Shows screen 0x41 (arg 0), assigns sResName implicitly to m_resResource via CResRef(const CExoString&), sets modal=1, closable=0, title StrRef=0x29b (667), callback=(-1, 1), reads screen ID/param, calls SetGuiInputMode(0, 1), allocates and queues CAppEvent, and returns 0. Caching pVM before sResName and using inline GetGuiManager() reproduces MSVC 7.1's exact callee-saved coloring (EBP=-1, ESI=screenId, EDI=screenParam) and shrink-wrapped pushes.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef(const CExoString& sStr);
    CResRef& operator=(const CResRef& rhs);
};

class CVirtualMachine {
public:
    int StackPopString(CExoString* pOut);
};

class CGuiScreen {
public:
    unsigned char m_pad00[0x1098];
    int m_nScreenId;                // +0x1098
    int m_nScreenParam;             // +0x109c
    CResRef m_resResource;          // +0x10a0

    void SetModal(int bModal);
    void SetClosable(int bClosable);
    void SetTitleStrRef(int nStrRef);
    void SetCallback(int nCallbackId, int bActive);
};

class CGuiManager {
public:
    void ShowScreen(int nScreenType, int bShow);
    CGuiScreen* GetScreen(int nScreenType);
};

struct CAppEvent {
    int m_nType;                    // +0x00
    int m_nParam1;                  // +0x04
    int m_nParam2;                  // +0x08
    int m_nParam3;                  // +0x0c
    int m_nParam4;                  // +0x10
    int m_nParam5;                  // +0x14
    int m_nParam6;                  // +0x18
    int m_nParam7;                  // +0x1c
    unsigned char m_bFlag;          // +0x20
    unsigned char m_pad21[0x3f];    // +0x21..0x5f
    int m_nParam8;                  // +0x60
    int m_nParam9;                  // +0x64
    int m_nParam10;                 // +0x68

    CAppEvent() {
        m_nParam4 = -1;
        m_nParam5 = 0;
        m_nParam6 = 0;
        m_nParam7 = 0;
        m_bFlag = 0;
        m_nParam1 = -1;
        m_nParam2 = -1;
        m_nParam3 = 0;
        m_nParam8 = -1;
        m_nType = 1;
        m_nParam9 = 0;
        m_nParam10 = 0;
    }
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    unsigned char m_padA0[0x14];
    CGuiManager* m_pGuiManager;         // +0xb4

    CGuiManager* GetGuiManager() {
        return m_pGuiManager;
    }

    void QueueEvent(CAppEvent* pEvent, int nPriority);
};

extern CAppManager* g_pAppManager;

extern "C" void SetGuiInputMode(int nMode, int bActive);

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandShowSpecialScreen(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandShowSpecialScreen(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sResName;
    if (!pVM->StackPopString(&sResName)) {
        return -100;
    }

    g_pAppManager->GetGuiManager()->ShowScreen(0x41, 0);
    CGuiScreen* pScreen = g_pAppManager->GetGuiManager()->GetScreen(0x41);
    pScreen->m_resResource = sResName;
    g_pAppManager->GetGuiManager()->GetScreen(0x41)->SetModal(1);
    g_pAppManager->GetGuiManager()->GetScreen(0x41)->SetClosable(0);
    g_pAppManager->GetGuiManager()->GetScreen(0x41)->SetTitleStrRef(0x29b);
    g_pAppManager->GetGuiManager()->GetScreen(0x41)->SetCallback(-1, 1);

    int nScreenId = g_pAppManager->GetGuiManager()->GetScreen(0x41)->m_nScreenId;
    int nScreenParam = g_pAppManager->GetGuiManager()->GetScreen(0x41)->m_nScreenParam;

    SetGuiInputMode(0, 1);

    CAppEvent* pEvent = new CAppEvent();
    pEvent->m_nParam1 = nScreenId;
    pEvent->m_nParam8 = nScreenParam;
    g_pAppManager->QueueEvent(pEvent, 0);

    return 0;
}
