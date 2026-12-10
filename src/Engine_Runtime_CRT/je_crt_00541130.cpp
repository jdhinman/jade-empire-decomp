// Function: je_crt_00541130
// Address:  0x00541130 (424 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:06:15.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541130
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora GUI quick-slot / hotbar panel controller (`CGuiQuickSlotPanel::UpdateHoverTooltip` in `Engine_Runtime_CRT.cpp`). Tracks hover start/cancel events over a selected slot and, once the hover delay reaches `0.5f` seconds, computes the screen-space anchor rectangle of the hovered slot and opens tooltip panel `0x51` populated with the player's slotted item.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CGuiQuickSlotPanel*` in `ecx` (preserved in `esi`); `nEventCode` (`int`) on stack (`ret 0x4`).
 * - `+0x04` (`m_nOriginX`), `+0x08` (`m_nOriginY`): panel screen-space origin added to local slot coordinates.
 * - `+0x28` (`m_pManagerProvider`): vtable slot `+0x00` returns `CGuiManager*` (`FindPanelById` at `0x55d9f0`, `OpenPanelById` at `0x5653b0`).
 * - `+0x4b4` (`m_oSlotList`): mouse-mode slot collection queried via `GetSlotAt(int)` (`0x5145e0`, returning `CSlotWidget*` whose `CGuiRect` lies at `+0x04`).
 * - `+0xe80`, `+0x1070`, `+0x1260`, `+0x1450`: four embedded `CGuiRect` (16-byte) rectangles (`0x1f0` stride) used when `g_bUseGamepadLayout` (`0x76cbe8`) is non-zero.
 * - `+0x1834` (`m_fHoverTimer`, `float`), `+0x183c` (`m_bHoverPending`, `int`), `+0x1840` (`m_nHoveredSlot`, `int`).
 * - `g_pAppManager` (`0x76c924`) -> `+0xa0` (`m_pClientExoApp`) -> `GetPlayerCharacter()` (`0x424700`), reading `m_aSlotItemIds[m_nHoveredSlot]` at `+0x810`.
 * 
 * Algorithm & Side Effects:
 * 1. Exits early if `m_nHoveredSlot < 0`.
 * 2. On `nEventCode == 3 || -3`, sets `m_bHoverPending = 1` if panel `0x51` is not already open. On `±1` or `±2`, clears `m_bHoverPending` and resets `m_fHoverTimer = 0.0f`.
 * 3. When `m_bHoverPending != 0` and `m_fHoverTimer >= 0.5f`, resets both, selects the slot's 16-byte `CGuiRect` from either `m_oSlotList` or the 4 gamepad slot rects, offsets `(nLeft, nTop)` by `(m_nOriginX, m_nOriginY)`, fetches the player character, opens panel `0x51`, sets `pTooltip->m_nSlotIndex = m_nHoveredSlot` (`+0x1a64`), passes `pPlayer->m_aSlotItemIds[m_nHoveredSlot]` to `0x58a270`, and positions the tooltip with `0x589d40(oRect)` by value.
 * 
 * Modding & Codegen Notes:
 * Modders adjusting tooltip popup responsiveness can change the `0.5f` (`0x6e1914`) hover threshold. MSVC 7.1 keeps `oRect.nLeft` and `oRect.nTop` in `edi`/`ebx`, spills `nWidth`/`nHeight` to `[esp+0x18]`/`[esp+0x1c]`, and passes the 16-byte `CGuiRect` by value via `sub esp, 0x10`.
 */

struct CGuiRect {
    int nLeft;
    int nTop;
    int nWidth;
    int nHeight;
};

struct CSlotWidget {
    unsigned char m_pad00[4];
    CGuiRect m_oRect;
};

class CSlotList {
public:
    CSlotWidget* GetSlotAt(int nIndex);
};

class CGuiTooltipPanel {
public:
    unsigned char m_pad00[0x1A64];
    int m_nSlotIndex;

    void SetTooltipItemId(int nItemId);
    void PositionNearRect(CGuiRect oRect);
};

class CGuiManager {
public:
    CGuiTooltipPanel* FindPanelById(int nPanelId);
    void OpenPanelById(int nPanelId, int bModal);
};

class CGuiManagerProvider {
public:
    virtual CGuiManager* GetGuiManager();
};

class CPlayerCharacter {
public:
    unsigned char m_pad00[0x810];
    int m_aSlotItemIds[8];
};

class CClientExoAppInternal {
public:
    CPlayerCharacter* GetPlayerCharacter();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;
extern int g_bUseGamepadLayout;

class CGuiQuickSlotPanel {
public:
    unsigned char m_pad00[4];
    int m_nOriginX;
    int m_nOriginY;
    unsigned char m_pad0C[0x1C];
    CGuiManagerProvider* m_pManagerProvider;
    unsigned char m_pad2C[0x488];
    CSlotList m_oSlotList;
    unsigned char m_pad4B5[0x9CB];
    CGuiRect m_oSlotRect0;
    unsigned char m_padE90[0x1E0];
    CGuiRect m_oSlotRect1;
    unsigned char m_pad1080[0x1E0];
    CGuiRect m_oSlotRect2;
    unsigned char m_pad1270[0x1E0];
    CGuiRect m_oSlotRect3;
    unsigned char m_pad1460[0x3D4];
    float m_fHoverTimer;
    unsigned char m_pad1838[4];
    int m_bHoverPending;
    int m_nHoveredSlot;

    void UpdateHoverTooltip(int nEventCode);
};

void CGuiQuickSlotPanel::UpdateHoverTooltip(int nEventCode) {
    if (m_nHoveredSlot < 0) {
        return;
    }
    if (nEventCode == 3 || nEventCode == -3) {
        CGuiManager* pMgr = m_pManagerProvider->GetGuiManager();
        if (!pMgr->FindPanelById(0x51)) {
            m_bHoverPending = 1;
        }
    } else if (nEventCode == 2 || nEventCode == -2 || nEventCode == 1 || nEventCode == -1) {
        m_bHoverPending = 0;
        m_fHoverTimer = 0.0f;
    }
    if (m_bHoverPending != 0 && m_fHoverTimer >= 0.5f) {
        m_bHoverPending = 0;
        m_fHoverTimer = 0.0f;
        CGuiRect oRect;
        oRect.nTop = 0;
        oRect.nLeft = 0;
        oRect.nHeight = 0;
        oRect.nWidth = 0;
        if (g_bUseGamepadLayout == 0) {
            oRect = m_oSlotList.GetSlotAt(m_nHoveredSlot)->m_oRect;
        } else if (m_nHoveredSlot == 0) {
            oRect = m_oSlotRect0;
        } else if (m_nHoveredSlot == 1) {
            oRect = m_oSlotRect1;
        } else if (m_nHoveredSlot == 2) {
            oRect = m_oSlotRect2;
        } else if (m_nHoveredSlot == 3) {
            oRect = m_oSlotRect3;
        }
        oRect.nLeft += m_nOriginX;
        oRect.nTop += m_nOriginY;
        CPlayerCharacter* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerCharacter();
        if (pPlayer != 0) {
            m_pManagerProvider->GetGuiManager()->OpenPanelById(0x51, 0);
            CGuiManager* pMgr = m_pManagerProvider->GetGuiManager();
            CGuiTooltipPanel* pTooltip = pMgr->FindPanelById(0x51);
            if (pTooltip != 0) {
                pTooltip->m_nSlotIndex = m_nHoveredSlot;
                pTooltip->SetTooltipItemId(pPlayer->m_aSlotItemIds[m_nHoveredSlot]);
                pTooltip->PositionNearRect(oRect);
            }
        }
    }
}
