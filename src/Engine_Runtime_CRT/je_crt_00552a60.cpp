// Function: je_crt_00552a60
// Address:  0x00552a60 (483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:49:29.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552a60
/*
 * Notes:
 * Engine_Runtime_CRT.cpp — CGuiPanelFollowers::UpdateFollowerDescription(int nHenchman) (VA 0x00552a60, 483 bytes, 140 instructions; called by `je_crt_00552db0`, `je_crt_005532e0`, and `CGuiPanelFollowers::CGuiPanelFollowers` at `je_crt_00553810`). Rebuilds the scrollable follower biography/description list box (`m_lbDesc` at `+0x35a8`) on the Followers (`"lti_henchmen"`) GUI panel for the selected follower index.
 * 
 * Calling convention & ABI: __thiscall with `this` (`CGuiPanelFollowers*`) in ECX (saved in EBX and spilled to `[esp+0x10]`), 1 stack argument `nCategory` (`nHenchman`, cleaned via `ret 0x4`), 0x24-byte local frame with C++ EH frame (`fs:0x0`) managing `operator new` construction of `GuiScrollItem` (state 0) and temporary empty `ExoString` (state 1).
 * 
 * Struct layouts & callees: `CGuiPanelFollowers` embeds `GuiListBox m_listBox` (`m_lbDesc`) at `+0x35a8` (holding `GuiExtent m_extent` at `+0x04` so height is `this+0x35b8`, `m_bScrollEnabled` bitfield bit 15 at `+0x514`, and prototype item pointer at `this+0x3acc`). `PlayerCharacter` (`CPlayerCreature`) stores its 13-entry follower table `m_aCategories[13]` at `+0xa28` (stride `0x8c`, `m_bVariantFlag` / current mode at `+0x60` -> `+0xa88`) and `m_nActiveCategory` (`m_nSelectedHenchman`) at `+0x1144` (`0xff` = none). `GuiScrollItem` (`0x1f0` bytes, inheriting `GuiControl`) embeds `GuiTextWidget m_textWidget` at `+0x15c` (`GuiTextField m_text` at `+0x1b8`). Callees: `GuiListBox::ClearItems` (`0x00522230`), `GameWorld::GetPlayerCharacter` (`0x00424700`), `operator new` (`0x006b27aa`), `GuiScrollItem::GuiScrollItem` (`0x00513d20`), `PlayerCharacter::HasCategoryEntry` (`0x004e6ad0`), `ExoString::ExoString`/`~ExoString` (`0x006534b0`/`0x005a1a50`), `GuiTextField::SetText`/`SetTextByStrRef` (`0x00529280`/`0x005292f0`), `GuiTextWidget::ComputeTextHeight` (`0x005277c0`), and `GuiListBox::AddItem` (`0x00523dd0`).
 * 
 * Behavior & invariants: Clears `m_listBox` and returns early if `GetPlayerCharacter()` is NULL. Maps dual-spirit follower index `10` (Wild Flower) to `8` or `7` using `GetActiveVariant()` (Chai Ka vs Ya Zhen). Allocates a `0x1f0`-byte `GuiScrollItem`, initializes it from the prototype's proto data (`vtable +0x40` / `+0x6c`), populates either the follower's description StrRef (if unlocked), locked fallback StrRef `107081` (`0x1a249`), or an empty string, resizes the item's height via `ComputeTextHeight(-1)`, inserts it into `m_listBox`, and toggles bit 15 (`m_bScrollEnabled`) when `extent.height > m_listBox.m_extent.height`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Combining BioWare's inline `PlayerCharacter::GetActiveVariant()` (producing the exact `jmp; xor al,al; xor edx,edx; test al,al; setne dl; add edx,7; mov ebp,edx` merge at L32-L39) with the inline `ClientApp::GetGameWorld()` accessor breaks VC7.1's `c2` graph-coloring tie in favor of `ebx` = `this`/`pProto`/`pWidget` and `edi` = `&m_listBox`, while `SetScrollEnabled(int b)` preserves `xor edx,edx; cmp; setg dl; shl edx,0xf` for a 140/140 (100%) match.
 */

#include "je_common.h"

struct GuiExtent {
    int left;
    int top;
    int width;
    int height;
};

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString(const char* szText);
    ~ExoString();
};

struct GuiTextField {
    uint32_t m_nDummy;
    void SetText(const ExoString& sText);
    void SetTextByStrRef(uint32_t nStrRef);
};

struct GuiTextWidget {
    uint8_t m_pad00[0x5c];
    GuiTextField m_text;

    int ComputeTextHeight(int nMaxWidth);
    void SetTextByStrRef(uint32_t nStrRef) {
        m_text.SetTextByStrRef(nStrRef);
    }
    void SetText(const ExoString& sText) {
        m_text.SetText(sText);
    }
};

struct GuiProtoData {
    uint32_t m_nHeader;
    uint32_t m_nSubData;
};

struct GuiControl {
    GuiExtent m_extent;

    virtual ~GuiControl();
    virtual void SetExtent(const GuiExtent* pExtent);
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual GuiProtoData* GetProtoData();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void InitFromProto(uint32_t* pSubData, GuiProtoData* pProtoData);
};

struct GuiScrollItem : public GuiControl {
    uint8_t m_pad14[0x148];
    GuiTextWidget m_textWidget;
    uint8_t m_pad1bc[0x34];

    GuiScrollItem();
};

struct GuiListBox {
    uint8_t m_pad00[0x04];
    GuiExtent m_extent;
    uint8_t m_pad14[0x500];
    uint32_t m_nFlagsLow : 15;
    uint32_t m_bScrollEnabled : 1;

    void ClearItems();
    void AddItem(GuiScrollItem*& pItem, int a, int b, int c, int d, int e);
    void SetScrollEnabled(int b) { m_bScrollEnabled = b; }
};

struct StyleCategoryEntry {
    uint8_t m_pad00[0x60];
    uint8_t m_bVariantFlag;
    uint8_t m_pad61[0x2b];
};

struct PlayerCharacter {
    uint8_t m_pad000[0xa28];
    StyleCategoryEntry m_aCategories[13];
    uint8_t m_nActiveCategory;

    uint8_t GetActiveVariant() {
        if (m_nActiveCategory != 0xFF) {
            return m_aCategories[m_nActiveCategory].m_bVariantFlag;
        }
        return 0;
    }
    bool HasCategoryEntry(int nCategory, int nSlot);
    uint32_t GetCategoryDescriptionStrRef(int nCategory);
};

struct GameWorld {
    PlayerCharacter* GetPlayerCharacter();
};

struct ClientApp {
    uint8_t m_pad00[0xa0];
    GameWorld* m_pGameWorld;
    GameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern ClientApp* g_pClientApp;
extern int g_bUseLocalizedEmptyText;

struct GuiStyleDescriptionPanel {
    uint8_t m_pad0000[0x35a8];
    GuiListBox m_listBox;
    uint8_t m_pad3ac0[0x3acc - 0x35a8 - sizeof(GuiListBox)];
    GuiControl* m_pItemPrototype;

    void UpdateCategoryDescription(int nCategory);
};

void GuiStyleDescriptionPanel::UpdateCategoryDescription(int nCategory) {
    m_listBox.ClearItems();
    PlayerCharacter* pPlayer = g_pClientApp->GetGameWorld()->GetPlayerCharacter();
    if (!pPlayer) {
        return;
    }

    if (nCategory == 10) {
        nCategory = (pPlayer->GetActiveVariant() != 0) ? 8 : 7;
    }

    GuiProtoData* pProto = m_pItemPrototype->GetProtoData();
    GuiScrollItem* pItem = new GuiScrollItem();
    pItem->InitFromProto(&pProto->m_nSubData, pProto);

    if (!pPlayer->HasCategoryEntry(nCategory, 0)) {
        if (g_bUseLocalizedEmptyText) {
            pItem->m_textWidget.SetTextByStrRef(107081);
        } else {
            ExoString sEmpty("");
            pItem->m_textWidget.m_text.SetText(sEmpty);
        }
    } else {
        GuiTextWidget* pWidget = &pItem->m_textWidget;
        pWidget->m_text.SetTextByStrRef(pPlayer->GetCategoryDescriptionStrRef(nCategory));
    }

    GuiExtent extent = pItem->m_extent;
    extent.height = pItem->m_textWidget.ComputeTextHeight(-1);
    pItem->SetExtent(&extent);

    m_listBox.AddItem(pItem, 1, 1, 0, 0, 1);
    m_listBox.SetScrollEnabled(extent.height > m_listBox.m_extent.height);
}
