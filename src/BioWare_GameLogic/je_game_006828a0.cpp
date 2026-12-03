// Function: je_game_006828a0
// Address:  0x006828a0 (1334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T01:14:54.680Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006828a0
/*
 * Notes:
 * GameLogicHost::HandleAreaTransitionOrMinigameEnd (sub_006828a0, 1334 bytes) coordinates post-encounter/minigame transition teardown and UI sequencing in Jade Empire. It resets the global subsystem and clears g_nGlobalFlag, stops the current sound track when m_nField2AC24 == 1, decrements m_nField2AC24, triggers sound cue 0x24b8, and notifies PartyManager with m_nField2AC28 and AreaObject::m_nField158. If the area has m_nField294 == 0, m_nField278 > 0, and GUI panel 0x68 is not open, it opens panel 0x68 and returns early. Otherwise, when m_bField2AAE0 == 0 it allocates either an EventBase (if m_bField3D8 != 0) or EventDerived (populated with NameProvider::GetName() and GameApp::m_nFieldD44C), copies AreaObject fields into m_sub2ABB0, configures GUI panel 0x41, and enqueues the event. When m_bField2AAE0 != 0, it closes panel 0x68 if open and, if GameApp::m_nFieldEB94 == 0, opens and configures panel 0x41, enqueues a fresh EventBase, closes panel 0x2c, and fades the screen to white (1,1,1).
 */

#include "je_common.h"

extern "C" char* CopyFixedString(char* dst, const char* src, uint32_t count);

struct GlobalSubsystem {
    void ResetState();
};

struct SoundManager {
    uint8_t m_pad000[0x2f0];
    uint16_t m_wCurrentTrack;

    void StopOrPlay(uint16_t trackId, int32_t arg2, int32_t arg3);
};

struct PartyManager {
    void NotifyState(int32_t field2ac28, int32_t field158);
};

struct GuiPanel {
    uint8_t m_pad0000[0x1098];
    int32_t m_nField1098;
    int32_t m_nField109C;

    void Method_0055b2b0(int32_t a);
    void Method_0055a490(int32_t a, int32_t b);
    void Method_00559fb0(int32_t a);
    void Method_00559fc0(int32_t a);
    void Method_279(int32_t a);
};

struct FadeColor {
    float r;
    float g;
    float b;
    FadeColor(float x, float y, float z) : r(x), g(y), b(z) {}
};

struct GuiManager {
    GuiPanel* GetPanel(int32_t panelId);
    void OpenPanel(int32_t panelId, int32_t flag);
    void ClosePanel(int32_t panelId);
    void FadeScreen(int32_t mode, int32_t a2, int32_t a3, FadeColor color);
};

struct GameApp {
    uint8_t m_pad0000[0xb4];
    GuiManager* m_pGuiMgr;
    PartyManager* m_pPartyMgr;
    uint8_t m_pad00bc[0xd44c - 0xbc];
    int32_t m_nFieldD44C;
    uint8_t m_padD450[0xeb94 - 0xd450];
    int32_t m_nFieldEB94;

    PartyManager* GetPartyMgr() const { return m_pPartyMgr; }
};

struct Sub0x50 {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    char m_szName[0x40];

    Sub0x50() {
        m_nField00 = -1;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_szName[0] = 0;
    }

    Sub0x50& operator=(const Sub0x50& rhs) {
        m_nField00 = rhs.m_nField00;
        m_nField04 = rhs.m_nField04;
        m_nField08 = rhs.m_nField08;
        m_nField0C = rhs.m_nField0C;
        CopyFixedString(m_szName, rhs.m_szName, 0x40);
        return *this;
    }
};

struct EventBase {
    int32_t m_nType;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    Sub0x50 m_sub10;
    int32_t m_nField60;
    int32_t m_nField64;
    int32_t m_nField68;

    EventBase() {
        m_nField04 = -1;
        m_nField08 = -1;
        m_nField0C = 0;
        m_nField60 = -1;
        m_nType = 1;
        m_nField64 = 0;
        m_nField68 = 0;
    }
};

struct StringArg12 {
    int32_t a;
    int32_t b;
    int32_t c;

    StringArg12(const StringArg12& rhs);
};

struct EventDerived : EventBase {
    uint8_t m_pad6c[0xf8 - 0x6c];

    EventDerived();
    void SetName(StringArg12 name);
    void SetSubData(Sub0x50* data);
};

struct EventQueue {
    void Enqueue(EventBase* ev, int32_t flag);
};

struct AreaObject {
    uint8_t m_pad000[0x158];
    int32_t m_nField158;
    uint8_t m_pad15c[0x278 - 0x15c];
    int32_t m_nField278;
    uint8_t m_pad27c[0x294 - 0x27c];
    int32_t m_nField294;

    int32_t Get158() const { return m_nField158; }
    int32_t Get294() const { return m_nField294; }
};

struct NameProvider {
    const StringArg12& GetName();
};

struct GameLogicHost {
    uint8_t m_pad00000[0x3d8];
    uint8_t m_bField3D8;
    uint8_t m_pad003d9[0x444 - 0x3d9];
    AreaObject* m_pAreaObj;
    uint8_t m_pad00448[0x2aad4 - 0x448];
    NameProvider m_nameProvider;
    uint8_t m_pad2aad5[0x2aae0 - 0x2aad5];
    uint8_t m_bField2AAE0;
    uint8_t m_pad2aae1[0x2abb0 - 0x2aae1];
    Sub0x50 m_sub2ABB0;
    uint8_t m_pad2ac00[0x2ac24 - 0x2ac00];
    int32_t m_nField2AC24;
    int32_t m_nField2AC28;

    AreaObject* GetAreaObj() const { return m_pAreaObj; }
    int32_t Get2AC28() const { return m_nField2AC28; }
    void sub_006828a0();
};

extern GlobalSubsystem g_subsystem;
extern int32_t g_nGlobalFlag;
extern SoundManager* g_pSoundMgr;
extern GameApp* g_pGameApp;
extern EventQueue* g_pEventQueue;

void GameLogicHost::sub_006828a0() {
    g_subsystem.ResetState();
    g_nGlobalFlag = 0;

    if (m_nField2AC24 == 1) {
        g_pSoundMgr->StopOrPlay(g_pSoundMgr->m_wCurrentTrack, 0, 0);
    }
    --m_nField2AC24;
    g_pSoundMgr->StopOrPlay(0x24b8, 0, 0);

    g_pGameApp->GetPartyMgr()->NotifyState(m_nField2AC28, m_pAreaObj->Get158());

    if (m_pAreaObj->Get294() == 0 && m_pAreaObj->m_nField278 > 0 &&
        g_pGameApp->m_pGuiMgr->GetPanel(0x68) == 0) {
        g_pGameApp->m_pGuiMgr->OpenPanel(0x68, 0);
        return;
    }

    
    if (m_bField2AAE0 == 0) {
        EventBase* evOut;
        if (m_bField3D8 != 0) {
            
            EventBase* ev = new EventBase();
            m_sub2ABB0.m_nField00 = m_pAreaObj->m_nField158;
            m_sub2ABB0.m_nField04 = m_pAreaObj->m_nField278;
            ev->m_sub10 = m_sub2ABB0;

            g_pGameApp->m_pGuiMgr->OpenPanel(0x41, 0);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055b2b0(0);
            ev->m_nField04 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField1098;
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055a490(-1, 1);
            ev->m_nField60 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField109C;
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_00559fb0(1);
            GuiManager* pGui1 = g_pGameApp->m_pGuiMgr;
            pGui1->GetPanel(0x41)->Method_00559fc0(0);
            g_pEventQueue->Enqueue(ev, 0);
        } else {
            
            EventDerived* dev = new EventDerived();
            dev->SetName(m_nameProvider.GetName());
            dev->m_nField64 = g_pGameApp->m_nFieldD44C;
            m_sub2ABB0.m_nField00 = m_pAreaObj->m_nField158;
            m_sub2ABB0.m_nField04 = m_pAreaObj->m_nField278;
            dev->SetSubData(&m_sub2ABB0);

            g_pGameApp->m_pGuiMgr->OpenPanel(0x41, 0);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055b2b0(0);
            dev->m_nField04 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField1098;
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055a490(-1, 1);
            dev->m_nField60 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField109C;
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_00559fb0(1);
            GuiManager* pGui2 = g_pGameApp->m_pGuiMgr;
            pGui2->GetPanel(0x41)->Method_00559fc0(0);
            g_pEventQueue->Enqueue(dev, 0);
        }
        return;
    } else {
        
        if (g_pGameApp->m_pGuiMgr->GetPanel(0x68) != 0) {
            g_pGameApp->m_pGuiMgr->ClosePanel(0x68);
        }
        if (g_pGameApp->m_nFieldEB94 == 0) {
            g_pGameApp->m_pGuiMgr->OpenPanel(0x41, 0);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055b2b0(0);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_00559fb0(0);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_279(0x29b);
            g_pGameApp->m_pGuiMgr->GetPanel(0x41)->Method_0055a490(-1, 1);

            EventBase* ev = new EventBase();
            ev->m_nField04 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField1098;
            ev->m_nField60 = g_pGameApp->m_pGuiMgr->GetPanel(0x41)->m_nField109C;
            g_pEventQueue->Enqueue(ev, 0);

            g_pGameApp->m_pGuiMgr->ClosePanel(0x2c);
            g_pGameApp->m_pGuiMgr->FadeScreen(1, 0, 0, FadeColor(1.0f, 1.0f, 1.0f));
        }

    }

}
