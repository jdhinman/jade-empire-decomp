// Function: je_ui_00544e20
// Address:  0x00544e20 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:29:10.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544e20
/*
 * Notes:
 * Sibling UI panel handler to je_ui_00544d10 servicing command 0x2f (e.g. the paired increment/decrement or next/previous button on the same panel). It clears bit 2 of the flags byte at +0x49, notifies the embedded widget at +0x620 via virtual slot +0x18 with command 0x2f and parameter a2, copies the 16-bit limit from +0xb40 into the embedded widget at +0xd4 (field +0x520), and calls je_crt_00523a40(m_wB3E, 0) on +0xd4 using the signed 16-bit value at +0xb3e. If +0xb3e equals 15 (0xf), it sets the text widget at +0x2d3c directly to TLK string reference 0x1fe88 via je_crt_005292f0; otherwise it clears g_pTlkMgr->m_pTlk10 (+0x10)->m_b0C (+0xc), fetches TLK string 0x1fe59 into a 16-byte CExoLocString via je_res_0065a180, constructs a local CExoString from its C-string, and applies it to +0x2d3c via je_crt_00529280. Modders customizing this UI screen should keep both je_ui_00544d10 and je_ui_00544e20 synchronized.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef short int16_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    const char* CStr() const;
};

struct CExoLocString : public CExoString {
    int32_t m_nStrRef;
};

struct CTlkTable {
    char m_pad0[0xc];
    uint8_t m_b0C;

    void GetString(int32_t nStrRef, CExoLocString* pOut, int32_t a, int32_t b);
};

struct CTlkMgr {
    char m_pad0[0x10];
    CTlkTable* m_pTlk10;
};

extern CTlkMgr* g_pTlkMgr;

struct CSubD4 {
    char m_pad0[0x520];
    int16_t m_w520;
    char m_pad522[0x620 - 0xd4 - 0x522];

    void SetVal(int32_t nVal, int32_t nFlag);
    void SetLimit(int16_t wLimit) {
        m_w520 = wLimit;
    }
};

struct CSub620 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18(int32_t a, int32_t b);
};

struct CSub2D3C {
    void SetStrRef(int32_t nStrRef);
    void SetText(const CExoString& sText);
};

struct CPanel {
    char m_pad0[0x49];
    uint8_t m_b49;
    char m_pad4A[0xd4 - 0x4a];
    CSubD4 m_subD4;
    CSub620 m_sub620;
    char m_pad624[0xb3e - 0x624];
    int16_t m_wB3E;
    int16_t m_wB40;
    char m_padB42[0x2d3c - 0xb42];
    CSub2D3C m_sub2D3C;

    void OnAction(int32_t a1, int32_t a2);
};

void CPanel::OnAction(int32_t a1, int32_t a2) {
    m_b49 &= ~4;
    m_sub620.V18(0x2f, a2);
    CSubD4* pSubD4 = &m_subD4;
    pSubD4->SetLimit(m_wB40);
    pSubD4->SetVal(m_wB3E, 0);
    if (m_wB3E == 0xf) {
        m_sub2D3C.SetStrRef(0x1fe88);
    } else {
        CExoLocString sTlk;
        CTlkTable* pTlk = g_pTlkMgr->m_pTlk10;
        pTlk->m_b0C = 0;
        pTlk->GetString(0x1fe59, &sTlk, 0, 1);
        CExoString sText(sTlk.CStr());
        m_sub2D3C.SetText(sText);
    }
}
