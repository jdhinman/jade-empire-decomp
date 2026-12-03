// Function: je_crt_0053d2e0
// Address:  0x0053d2e0 (1648 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:59:43.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053d2e0
/*
 * Notes:
 * Destructor for a large Jade Empire GUI panel (0x40fc bytes, derived from the 0xd4-byte GuiPanelBase) owning 31 embedded UI controls and two dynamic pointer arrays (+0x40e4 and +0x40f0). Iterates over all entries in the panel item array (+0x40e4), deleting each non-null CPanelItem pointer (with standard CExoArrayList bounds logging at array.h line 0x72b), frees and clears the array backing buffer, sets the global input manager flag (+0x34) to 1, and unregisters the panel from panel registry slot 0x5f via GuiManager::GetRegistry() (invoking RemovePanel/OnRemove if registered, then OnClose(0x5f)). Destroys all member sub-objects in exact reverse declaration order: both dynamic arrays (+0x40f0, +0x40e4), six labels (+0x3edc..+0x352c), five buttons (+0x3268..+0x2758), one list box (+0x220c), three sliders (+0x1fe0..+0x1b88), nine labels (+0x1998..+0x0a18), one button (+0x0754), three labels (+0x0564..+0x0184), a custom virtual control (+0x00e8, deleting its +0x98 child), a 12-byte sub-object (+0x00dc), and finally GuiPanelBase. Modders extending this panel must ensure custom items added to +0x40e4 are heap-allocated CPanelItem instances.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern void __cdecl MemFree(void* p);

struct CLogSink {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint8_t m_pad[8];
    CLogSink* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CInputMgr {
    uint8_t m_pad[0x34];
    int32_t m_34;
};

extern CInputMgr* g_pInputMgr;

struct CPanelItem {
    ~CPanelItem();
};

template <typename T>
struct CExoArrayList {
    int32_t m_nLen;
    int32_t m_nCap;
    T* m_pData;

    ~CExoArrayList() {
        if (m_pData != 0) {
            MemFree(m_pData);
        }
    }

    T& operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nLen) {
            g_pLogHolder->m_pLog->LogError(0x72b, "array.h", 0);
        }
        return m_pData[idx];
    }

    void Clear() {
        if (m_pData != 0) {
            MemFree(m_pData);
            m_pData = 0;
            m_nCap = 0;
        }
        m_nLen = 0;
    }
};

struct CSubPartA {
    uint8_t m_data[0xc4];
    ~CSubPartA();
};

struct CSubPartB {
    uint8_t m_data[0x94];
    ~CSubPartB();
};

struct GuiControlBase {
    uint8_t m_data[0x98];
    ~GuiControlBase();
};

struct GuiVirtControlBase {
    uint8_t m_data[0x98 - 4];
    virtual ~GuiVirtControlBase();
};

struct GuiLabel : GuiControlBase {
    CSubPartA m_98;
    CSubPartB m_15c;
    __forceinline ~GuiLabel() {}
};

struct GuiSliderBase {
    uint8_t m_data[0xa4];
    ~GuiSliderBase();
};

struct GuiSlider : GuiSliderBase {
    CSubPartA m_a4;
    CSubPartB m_168;
    uint8_t m_tail[0x22c - 0x168 - sizeof(CSubPartB)];
    __forceinline ~GuiSlider() {}
};

struct GuiButton {
    uint8_t m_data[0x2c4];
    ~GuiButton();
};

struct GuiListBox {
    uint8_t m_data[0x54c];
    ~GuiListBox();
};

struct CSubVirt {
    virtual ~CSubVirt();
};

struct GuiCustomCtrl : GuiVirtControlBase {
    CSubVirt* m_98;
    virtual __forceinline ~GuiCustomCtrl() {
        delete m_98;
        m_98 = 0;
    }
};

struct GuiSmallSub {
    uint8_t m_data[0x0c];
    ~GuiSmallSub();
};

struct CPanelHolder {
    void OnRemove();
};

struct CPanelRegistry {
    int32_t HasPanel(int32_t nId);
    CPanelHolder* RemovePanel(int32_t nId, void* pPanel);
    void OnClose(int32_t nId);
};

struct GuiManager {
    virtual CPanelRegistry* GetRegistry();
};

struct GuiPanelBase {
    uint8_t m_pad0[0x28 - 4];
    GuiManager* m_pMgr;
    uint8_t m_pad1[0xd4 - 0x2c];
    virtual ~GuiPanelBase();
};

struct GuiComplexPanel : GuiPanelBase {
    uint8_t m_pad_d4[8];
    GuiSmallSub m_00dc;
    GuiCustomCtrl m_00e8;
    GuiLabel m_0184;
    GuiLabel m_0374;
    GuiLabel m_0564;
    GuiButton m_0754;
    GuiLabel m_0a18;
    GuiLabel m_0c08;
    GuiLabel m_0df8;
    GuiLabel m_0fe8;
    GuiLabel m_11d8;
    GuiLabel m_13c8;
    GuiLabel m_15b8;
    GuiLabel m_17a8;
    GuiLabel m_1998;
    GuiSlider m_1b88;
    GuiSlider m_1db4;
    GuiSlider m_1fe0;
    GuiListBox m_220c;
    GuiButton m_2758;
    GuiButton m_2a1c;
    GuiButton m_2ce0;
    GuiButton m_2fa4;
    GuiButton m_3268;
    GuiLabel m_352c;
    GuiLabel m_371c;
    GuiLabel m_390c;
    GuiLabel m_3afc;
    GuiLabel m_3cec;
    GuiLabel m_3edc;
    uint8_t m_pad_40cc[0x18];
    CExoArrayList<CPanelItem*> m_40e0;
    CExoArrayList<void*> m_40f0;

    virtual ~GuiComplexPanel();
};

GuiComplexPanel::~GuiComplexPanel() {
    int32_t nLen = m_40e0.m_nLen;
    int32_t i = 0;
    if (nLen > 0) {
        do {
            delete m_40e0[i];
            ++i;
        } while (i < m_40e0.m_nLen);
    }
    m_40e0.Clear();
    g_pInputMgr->m_34 = 1;
    CPanelRegistry* pReg1 = m_pMgr->GetRegistry();
    if (pReg1->HasPanel(0x5f)) {
        CPanelRegistry* pReg2 = m_pMgr->GetRegistry();
        pReg2->RemovePanel(0x5f, this)->OnRemove();
    }
    m_pMgr->GetRegistry()->OnClose(0x5f);
}
