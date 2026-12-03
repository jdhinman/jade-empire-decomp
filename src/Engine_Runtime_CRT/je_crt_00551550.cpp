// Function: je_crt_00551550
// Address:  0x00551550 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:43:07.214Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00551550
/*
 * Notes:
 * CGuiStatPanel::RefreshFromPlayer initializes a GUI stat slider and numeric label from the active player's float attribute at offset +0x488 and the maximum value defined in the last row (column 1) of the 2DA table at m_p2DA (+0x148c). It fetches the player object via g_pApp->m_pMgrA0->GetPlayer(), queries the 2DA row count via virtual slot +0x08 on m_p2DA->m_sub1C, decrements the row index to address the final row, and reads column 1 via GetIntEntry (defaulting to 0 via a branchless mask if the lookup fails). It truncates pPlayer->m_f488 to an integer using an inline x87 ftol2 sequence, configures m_slider2C8 (+0x2c8) with SetMax(nMax) and SetValue(nCur, 0), formats nCur into a temporary CExoString for m_lbl6AC.SetText (+0x6ac), and marks m_bInitialized (+0x1490) = 1. Modders editing progression caps in the backing 2DA can add rows to raise the slider's maximum automatically.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(int32_t nVal);
    ~CExoString();
};

class CPlayer {
public:
    uint8_t m_pad00[0x488];
    float m_f488;
};

class CMgrA0 {
public:
    CPlayer* GetPlayer();
};

class CApp {
public:
    uint8_t m_pad00[0xa0];
    CMgrA0* m_pMgrA0;
};

extern CApp* g_pApp;

class C2DASub {
public:
    virtual void V0();
    virtual void V1();
    virtual int32_t GetRowCount();
};

class C2DA {
public:
    uint8_t m_pad00[0x1c];
    C2DASub m_sub1C;

    int32_t GetIntEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
    int32_t ReadInt(int32_t nRow, int32_t nCol) {
        int32_t nVal;
        return GetIntEntry(nRow, nCol, &nVal) ? nVal : 0;
    }
};

class CGuiSlider {
public:
    uint8_t m_pad[0x3e4];
    void SetMax(int32_t nMax);
    void SetValue(int32_t nVal, int32_t flag);
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiStatPanel {
public:
    uint8_t m_pad00[0x2c8];
    CGuiSlider m_slider2C8;
    CGuiLabel m_lbl6AC;
    uint8_t m_pad6B0[0xddc];
    C2DA* m_p2DA;
    int32_t m_bInitialized;

    void RefreshFromPlayer();
};

void CGuiStatPanel::RefreshFromPlayer() {
    CPlayer* pPlayer = g_pApp->m_pMgrA0->GetPlayer();
    int32_t nRow = m_p2DA->m_sub1C.GetRowCount();
    --nRow;
    int32_t nMax = m_p2DA->ReadInt(nRow, 1);
    int32_t nCur = (int32_t)pPlayer->m_f488;
    m_slider2C8.SetMax(nMax);
    m_slider2C8.SetValue(nCur, 0);
    m_lbl6AC.SetText(CExoString(nCur));
    m_bInitialized = 1;
}
