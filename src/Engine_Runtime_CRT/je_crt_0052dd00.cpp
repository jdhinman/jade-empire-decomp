// Function: je_crt_0052dd00
// Address:  0x0052dd00 (668 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:23:12.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052dd00
/*
 * Notes:
 * Virtual destructor for a large composite GUI panel class (CGuiPanel, total layout exceeding 0x2A5C bytes). Before unwinding its 17 embedded UI widget members and base class CGuiBase, the destructor checks whether the item manager pointer at +0x2650 is non-null; if present, it iterates over the tracked item ID array (CIntArray at +0x2A3C, with bounds-checked operator[] logging error 0x72B on out-of-range access), resolves each item via CItemMgr::FindItem(id, 1), and clears flag bit 0x10 at CItem+0x38. It then destroys the trailing widget at +0x2A4C, frees the integer array buffer at +0x2A48, and unwinds six compound widget sub-objects (size 0x1F0 each, with embedded sub-members at +0x98 and +0x15C), three 0x54C-byte widgets, one 0x2C8-byte widget, four 0x2C4-byte widgets, and finally the CGuiBase base class. Useful for modders inspecting UI panel memory layouts or tracking why item highlight/selection bit 0x10 is cleared when a menu panel closes.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

void __cdecl operator delete(void* pPtr);

struct CLogger {
    void LogError(int32_t nCode, const char* szMsg, int32_t nArg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLogger* m_pLogger;
};

extern CLogHolder* g_pLogHolder;

struct CItem {
    uint8_t m_pad[0x38];
    uint8_t m_bFlags38;
};

struct CItemMgr {
    CItem* FindItem(int32_t nId, int32_t bFlag);
};

struct CIntArray {
    uint32_t m_nAlloc;
    int32_t m_nCount;
    uint32_t m_nPad;
    int32_t* m_pData;

    ~CIntArray() {
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }

    int32_t& operator[](int32_t i) {
        if (i < 0 || i >= m_nCount) {
            g_pLogHolder->m_pLogger->LogError(0x72b, "bounds", 0);
        }
        return m_pData[i];
    }
};

struct CSubBase {
    uint8_t m_pad[0x98];
    ~CSubBase();
};

struct CMember98 {
    uint8_t m_pad[0xc4];
    ~CMember98();
};

struct CMember15C {
    uint8_t m_pad[0x94];
    ~CMember15C();
};

struct CCompoundWidget : public CSubBase {
    CMember98 m_m98;
    CMember15C m_m15c;
};

struct CWidget2C4 {
    uint8_t m_pad[0x2c4];
    ~CWidget2C4();
};

struct CWidget2C8 {
    uint8_t m_pad[0x2c8];
    ~CWidget2C8();
};

struct CWidget54C {
    uint8_t m_pad[0x54c];
    ~CWidget54C();
};

struct CWidgetTail {
    uint8_t m_pad[0x10];
    ~CWidgetTail();
};

struct CGuiBase {
    uint8_t m_pad[0xd0];
    virtual ~CGuiBase();
};

struct CGuiPanel : public CGuiBase {
    CWidget2C4 m_w0d4;
    CWidget2C4 m_w398;
    CWidget2C4 m_w65c;
    CWidget2C4 m_w920;
    CWidget2C8 m_wbe4;
    CWidget54C m_weac;
    CWidget54C m_w13f8;
    CCompoundWidget m_c1944;
    CCompoundWidget m_c1b34;
    CCompoundWidget m_c1d24;
    CWidget54C m_w1f14;
    CCompoundWidget m_c2460;
    CItemMgr* m_pMgr;
    uint32_t m_pad2654[2];
    CCompoundWidget m_c265c;
    CCompoundWidget m_c284c;
    CIntArray m_arr;
    CWidgetTail m_tail;

    virtual ~CGuiPanel();
};

CGuiPanel::~CGuiPanel() {
    if (m_pMgr != 0) {
        int32_t nCount = m_arr.m_nCount;
        for (int32_t i = 0; i < nCount; ++i) {
            CItem* pItem = m_pMgr->FindItem(m_arr[i], 1);
            if (pItem != 0) {
                pItem->m_bFlags38 &= 0xef;
            }
        }
    }
}
