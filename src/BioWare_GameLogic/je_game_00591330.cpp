// Function: je_game_00591330
// Address:  0x00591330 (391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:55:11.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591330
/*
 * Notes:
 * Populates the three style selection slots and resizes the description frame in CGuiStyleSelectPanel (BioWare_GameLogic.cpp).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGuiStyleSelectPanel* GUI panel instance.
 * - `pEntryIds` ([esp+0x40]): pointer to 3 style table indices (`-1` = empty slot).
 * - `+0x00D4 m_aSlots[3]`: three `0x1F0`-byte `CGuiSlotLabel` widgets (`+0x54 m_fade`, `+0xF0 m_texture`, `+0xFC m_alpha`).
 * - `+0x06A4 m_descFrame`: `CGuiDescFrame` (vtable +0x04 `SetRect`, `m_rect` +0x04, `m_nFlags` at panel `+0x06DC`).
 * - `+0x0794 m_descHeader`, `+0x0800 m_descBody`, `+0x085C m_descText`; `+0x1470 m_aSlotIds[3]`, `+0x147C m_nSelectedSlot`, `+0x1480 m_nActiveCount`.
 * - `g_pRulesManager->m_pStyleEntries` (`+0x20DBC`): `0x84`-byte entries (`+0x64 m_resIcon`, `+0x78 m_nDescStrRef`).
 * 
 * Algorithm & Codegen:
 * - For each slot 0..2: valid IDs assign the entry's icon `CResRef` to the slot texture and increment `m_nActiveCount`; empty slots fade alpha to `0.0f` over `0.1f` s.
 * - If slot 0 is valid, selects slot 0, sets description StrRef, and updates `m_descFrame` height to `GetContentHeight(1) + GetPadding() * 2`. Clears flag bit 1 when `m_nActiveCount == 0`.
 * - `uint32_t[4]` avoids `/GS`, `GuiAlphaValue(float)` materializes `[esp+0x10]`, and caching `pEntries` enables `/G7` to match all 105 instructions.
 */

#include "je_common.h"

class CExoStringEx {
public:
    CExoStringEx();
    ~CExoStringEx();

    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nAllocId;
};

class CResRefEx {
public:
    CResRefEx(const char* pStr);
    const char* GetResRefStr() const;

    uint32_t m_resRef[4];
};

struct CStyleTableEntry {
    unsigned char m_pad00[0x64];
    CResRefEx m_resIcon;
    unsigned char m_pad74[0x4];
    int m_nDescStrRef;
    unsigned char m_pad7C[0x8];
};

class CRulesManager {
public:
    unsigned char m_pad00000[0x20dbc];
    CStyleTableEntry* m_pStyleEntries;
};

extern CRulesManager* g_pRulesManager;

struct GuiRect {
    int left;
    int top;
    int height;
    int width;
};

struct GuiAlphaValue {
    float value;
    GuiAlphaValue(float v) : value(v) {}
};

class CGuiFadeController {
public:
    void FadeAlpha(GuiAlphaValue startAlpha, float endAlpha, float duration, float delay, int bLoop, int bFlag);
};

class CGuiTextureSlot {
public:
    void SetTexture(const CResRefEx& resRef, int bFlag);
};

class CGuiSlotLabel {
public:
    unsigned char m_pad00[0x54];
    CGuiFadeController m_fade;
    unsigned char m_pad55[0x9b];
    CGuiTextureSlot m_texture;
    unsigned char m_padF1[0xb];
    float m_alpha;
    unsigned char m_pad100[0xf0];
};

class CGuiDescFrame {
public:
    virtual void Unused00();
    virtual void SetRect(GuiRect* pRect);

    GuiRect m_rect;
    unsigned char m_pad14[0x24];
    uint32_t m_nFlags;
};

class CGuiDescHeader {
public:
    int GetPadding();
};

class CGuiDescBody {
public:
    int GetContentHeight(int bIncludeSpacing);
};

class CGuiDescText {
public:
    void SetStrRef(int nStrRef);
};

class CGuiStyleSelectPanel {
public:
    void PopulateSlots(int* pEntryIds);

    unsigned char m_pad0000[0xd4];
    CGuiSlotLabel m_aSlots[3];
    CGuiDescFrame m_descFrame;
    unsigned char m_pad06E0[0xb4];
    CGuiDescHeader m_descHeader;
    unsigned char m_pad0795[0x6b];
    CGuiDescBody m_descBody;
    unsigned char m_pad0801[0x5b];
    CGuiDescText m_descText;
    unsigned char m_pad085D[0xc13];
    int m_aSlotIds[3];
    int m_nSelectedSlot;
    int m_nActiveCount;
};

void CGuiStyleSelectPanel::PopulateSlots(int* pEntryIds) {
    CExoStringEx sUnused;

    for (int i = 0; i < 3; ++i) {
        m_aSlotIds[i] = pEntryIds[i];
        if (m_aSlotIds[i] != -1) {
            CStyleTableEntry* pEntries = g_pRulesManager->m_pStyleEntries;
            CResRefEx resIcon(pEntries[m_aSlotIds[i]].m_resIcon.GetResRefStr());
            m_aSlots[i].m_texture.SetTexture(resIcon, 0);
            ++m_nActiveCount;
        } else {
            m_aSlots[i].m_fade.FadeAlpha(GuiAlphaValue(m_aSlots[i].m_alpha), 0.0f, 0.1f, 0.0f, 0, 1);
        }
    }

    if (m_aSlotIds[0] != -1) {
        m_nSelectedSlot = 0;
        CStyleTableEntry* pEntries = g_pRulesManager->m_pStyleEntries;
        m_descText.SetStrRef(pEntries[m_aSlotIds[0]].m_nDescStrRef);
        GuiRect rect = m_descFrame.m_rect;
        int nPadding = m_descHeader.GetPadding();
        int nHeight = m_descBody.GetContentHeight(1);
        rect.height = nHeight + nPadding * 2;
        CGuiDescFrame* pFrame = &m_descFrame;
        pFrame->SetRect(&rect);
    }

    if (m_nActiveCount == 0) {
        m_descFrame.m_nFlags &= ~2;
    }
}
