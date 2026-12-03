// Function: je_crt_0056b4b0
// Address:  0x0056b4b0 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:52:12.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056b4b0
/*
 * Notes:
 * Virtual destructor for a UI panel class derived from the 0xd4-byte base GUI panel (CBasePanel). On teardown it restores the derived vtable pointer, stops the panel embedded audio object at +0x155C with argument 1, and unregisters the audio handle/identifier at +0x1558 from the global audio manager. It then unwinds and destroys nine member subobjects in reverse order: the audio object (+0x155C), four 0x1F0-byte widget controls (+0x1368, +0x1178, +0x0F88, +0x0D98), one 0x54C-byte compound list/text widget (+0x084C), one more 0x1F0-byte widget (+0x065C), two 0x2C4-byte widgets (+0x0398, +0x00D4), and finally the CBasePanel base class. UI modders inspecting panel memory layouts can use these exact subobject offsets to locate individual controls and the panel audio handle.
 */

typedef int int32_t;

struct CBasePanel {
    char m_pad[0xd0];
    virtual ~CBasePanel();
};

struct CWidgetA {
    char m_pad[0x2c4];
    ~CWidgetA();
};

struct CWidgetB {
    char m_pad[0x1f0];
    ~CWidgetB();
};

struct CWidgetC {
    char m_pad[0x54c];
    ~CWidgetC();
};

struct CSoundObj {
    int32_t m_n00;
    void Stop(int32_t nFlag);
    ~CSoundObj();
};

struct CAudioMgr {
    void Unregister(int32_t* pId);
};

extern CAudioMgr* g_pAudioMgr;

struct CDialogPanel : public CBasePanel {
    CWidgetA m_w00D4;
    CWidgetA m_w0398;
    CWidgetB m_w065C;
    CWidgetC m_w084C;
    CWidgetB m_w0D98;
    CWidgetB m_w0F88;
    CWidgetB m_w1178;
    CWidgetB m_w1368;
    int32_t m_nSoundId;
    CSoundObj m_sound;

    virtual ~CDialogPanel();
};

CDialogPanel::~CDialogPanel() {
    m_sound.Stop(1);
    g_pAudioMgr->Unregister(&m_nSoundId);
}
