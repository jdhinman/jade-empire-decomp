// Function: je_ui_00548cc0
// Address:  0x00548cc0 (599 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:41:38.031Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00548cc0
/*
 * Notes:
 * CCharSheetMenu::UpdateStats refreshes nine character-sheet labels from the current player. __thiscall method; no stack args; this in ECX. It reads Charm, Intimidate, Intuition, Body, Spirit, and Mind from CPlayer, clamping Body, Spirit, and Mind to a minimum of 1; absent player leaves numeric fields zero. It constructs temporary CExoString objects from integer values and sends them to m_lbl1fa0=Charm; m_lbl1400=Intimidate; m_lbl0860=Intuition; m_lbl2380=Body; m_lbl1020=Body; m_lbl2760=Spirit; m_lbl1bc0=Spirit; m_lbl17e0=Mind; m_lbl0c40=Mind. The matching C++ uses an inline ClampMin1Out helper solely to preserve C2 scheduling; it has no runtime helper call after inlining and changes no game-data layout. Player stat reads include virtual Charm (vtable 0x148), Intimidate (0x14c), Intuition (0x150), plus inlined fields m_nBody93c, m_nSpirit940, m_nMind944. Engine pointer g_pEngine -> m_pArea -> GetPlayer; null-safe.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(int32_t nVal);
    ~CExoString();
};

struct CPlayer {
    virtual void Slot000(); virtual void Slot004(); virtual void Slot008(); virtual void Slot00c();
    virtual void Slot010(); virtual void Slot014(); virtual void Slot018(); virtual void Slot01c();
    virtual void Slot020(); virtual void Slot024(); virtual void Slot028(); virtual void Slot02c();
    virtual void Slot030(); virtual void Slot034(); virtual void Slot038(); virtual void Slot03c();
    virtual void Slot040(); virtual void Slot044(); virtual void Slot048(); virtual void Slot04c();
    virtual void Slot050(); virtual void Slot054(); virtual void Slot058(); virtual void Slot05c();
    virtual void Slot060(); virtual void Slot064(); virtual void Slot068(); virtual void Slot06c();
    virtual void Slot070(); virtual void Slot074(); virtual void Slot078(); virtual void Slot07c();
    virtual void Slot080(); virtual void Slot084(); virtual void Slot088(); virtual void Slot08c();
    virtual void Slot090(); virtual void Slot094(); virtual void Slot098(); virtual void Slot09c();
    virtual void Slot0a0(); virtual void Slot0a4(); virtual void Slot0a8(); virtual void Slot0ac();
    virtual void Slot0b0(); virtual void Slot0b4(); virtual void Slot0b8(); virtual void Slot0bc();
    virtual void Slot0c0(); virtual void Slot0c4(); virtual void Slot0c8(); virtual void Slot0cc();
    virtual void Slot0d0(); virtual void Slot0d4(); virtual void Slot0d8(); virtual void Slot0dc();
    virtual void Slot0e0(); virtual void Slot0e4(); virtual void Slot0e8(); virtual void Slot0ec();
    virtual void Slot0f0(); virtual void Slot0f4(); virtual void Slot0f8(); virtual void Slot0fc();
    virtual void Slot100(); virtual void Slot104(); virtual void Slot108(); virtual void Slot10c();
    virtual void Slot110(); virtual void Slot114(); virtual void Slot118(); virtual void Slot11c();
    virtual void Slot120(); virtual void Slot124(); virtual void Slot128(); virtual void Slot12c();
    virtual void Slot130(); virtual void Slot134(); virtual void Slot138(); virtual void Slot13c();
    virtual void Slot140(); virtual void Slot144();
    virtual int32_t GetCharm();
    virtual int32_t GetIntuition();
    virtual int32_t GetIntimidate();

    uint8_t m_pad[0x93c - 4];
    int32_t m_nBody93c;
    int32_t m_nSpirit940;
    int32_t m_nMind944;

    int32_t GetBody() { int32_t v = m_nBody93c; if (v < 1) v = 1; return v; }
    int32_t GetSpirit() { return m_nSpirit940 >= 1 ? m_nSpirit940 : 1; }
    int32_t GetMind() { int32_t v = m_nMind944; if (v < 1) v = 1; return v; }
};

struct CArea {
    CPlayer* GetPlayer();
};

struct CEngineHolder {
    uint8_t m_pad[0xa0];
    CArea* m_pArea;
};

extern CEngineHolder* g_pEngine;

struct CLabel {
    void SetText(const CExoString& sText);
};

struct CCharSheetMenu {
    uint8_t m_pad0[0x860];
    CLabel m_lbl0860;
    uint8_t m_pad1[0xc40 - 0x861];
    CLabel m_lbl0c40;
    uint8_t m_pad2[0x1020 - 0xc41];
    CLabel m_lbl1020;
    uint8_t m_pad3[0x1400 - 0x1021];
    CLabel m_lbl1400;
    uint8_t m_pad4[0x17e0 - 0x1401];
    CLabel m_lbl17e0;
    uint8_t m_pad5[0x1bc0 - 0x17e1];
    CLabel m_lbl1bc0;
    uint8_t m_pad6[0x1fa0 - 0x1bc1];
    CLabel m_lbl1fa0;
    uint8_t m_pad7[0x2380 - 0x1fa1];
    CLabel m_lbl2380;
    uint8_t m_pad8[0x2760 - 0x2381];
    CLabel m_lbl2760;

    void UpdateStats();
};

__forceinline void ClampMin1Out(int32_t in, int32_t& out) {
    int32_t tmp;
    if (in < 1) {
        tmp = 1;
    } else {
        tmp = in;
    }
    out = tmp;
}

void CCharSheetMenu::UpdateStats() {
    int32_t nCharm = 0;
    int32_t nIntimidate = 0;
    int32_t nIntuition = 0;
    int32_t nBody = 0;
    int32_t nMind = 0;
    int32_t nSpirit = 0;

    CPlayer* pPlayer = g_pEngine->m_pArea->GetPlayer();
    if (pPlayer != 0) {
        nCharm = pPlayer->GetCharm();
        nIntimidate = pPlayer->GetIntimidate();
        nIntuition = pPlayer->GetIntuition();
        nBody = pPlayer->GetBody();
        int32_t nSp = pPlayer->GetSpirit();
        nSpirit = nSp;
        ClampMin1Out(pPlayer->m_nMind944, nMind);
    }

    m_lbl1fa0.SetText(CExoString(nCharm));
    m_lbl2380.SetText(CExoString(nBody));
    m_lbl2760.SetText(CExoString(nSpirit));
    m_lbl1400.SetText(CExoString(nIntimidate));
    m_lbl17e0.SetText(CExoString(nMind));
    m_lbl1bc0.SetText(CExoString(nSpirit));
    m_lbl0860.SetText(CExoString(nIntuition));
    m_lbl0c40.SetText(CExoString(nMind));
    m_lbl1020.SetText(CExoString(nBody));
}
