// Function: je_crt_0057a710
// Address:  0x0057a710 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:11:16.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057a710
/*
 * Notes:
 * Subsystem: GUI Quest / List Screen Item Activation (`CGuiQuestScreen`, `CGuiListWidget`, `CGuiAnimator`).
 * 
 * Role: `CGuiQuestScreen::OnItemActivated(CGuiSender* pSender, int nEvent)` (`__thiscall`, 2 stack parameters) responds to confirmation events (`nEvent == 1` or `&g_ConfirmEventToken` at `0x75b528`), capturing the sender list's selected index and either refreshing details (when `m_nSubMode >= 0`) or transitioning UI focus to `m_ListC`.
 * 
 * Parameters & Key Struct Offsets (`CGuiQuestScreen`):
 * - `this` (`ecx`, preserved in `esi`): Screen instance.
 *   - vtable `+0x8` (slot 2): `SetFocusedControl(void* pControl, int bParam)`.
 *   - `+0x6a8`, `+0xbf4`, `+0x168c`: Three `CGuiListWidget` controls (`m_ListA`, `m_ListB`, `m_ListC`; `SetSelection` at `0x523a40`).
 *   - `+0x23b0`: `CGuiAnimator m_Animator` (`PlayAnimation(0x79)` at `0x5292f0`).
 *   - `+0x23e8`: `int m_nSelectedRow` — updated from `pSender->m_pHost->GetListBox()->m_nSelectedIndex` (`short` at `+0x51e`).
 *   - `+0x23ec`: `int m_nSubMode` (`>= 0` refreshes details; `< 0` transitions to `m_ListC`).
 * - `pSender` (`[esp+0x8]` after `push esi`), `nEvent` (`[esp+0x8]` at entry).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless `nEvent == 1 || nEvent == (int)&g_ConfirmEventToken`.
 * 2. Reads `m_nSelectedRow = pSender->m_pHost->GetListBox()->m_nSelectedIndex` (via `pSender+0x28` vtable `+0x10`).
 * 3. If `m_nSubMode >= 0`, calls `UpdateDetails()` (`0x57a480`) and returns.
 * 4. Otherwise hides `m_ListA` and `m_ListB` via `SetControlVisible(..., 0)` (`0x579c50`), plays animation `0x79`, selects row `0` in `m_ListC`, and focuses `m_ListC`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push edi` inside the `m_nSubMode < 0` branch to cache `&m_ListC` across `SetSelection` and `SetFocusedControl`, and interleaves `cmp [esi+0x23ec], 0` before sign-extending `WORD PTR [eax+0x51e]`.
 */

extern int g_ConfirmEventToken;

struct CGuiListBox {
    unsigned char m_pad00[0x51e];
    short m_nSelectedIndex;
};

struct CGuiListHost {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual CGuiListBox* GetListBox();
};

struct CGuiSender {
    unsigned char m_pad00[0x28];
    CGuiListHost* m_pHost;
};

struct CGuiListWidget {
    unsigned char m_pad00[0x54c];
    void SetSelection(int nIndex, int bNotify);
};

struct CGuiAnimator {
    int m_nDummy;
    void PlayAnimation(int nAnimID);
};

class CGuiQuestScreen {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void SetFocusedControl(void* pControl, int bParam);

    unsigned char m_pad04[0x6a4];
    CGuiListWidget m_ListA;
    CGuiListWidget m_ListB;
    unsigned char m_pad1140[0x54c];
    CGuiListWidget m_ListC;
    unsigned char m_pad1BD8[0x7d8];
    CGuiAnimator m_Animator;
    unsigned char m_pad23B4[0x34];
    int m_nSelectedRow;
    int m_nSubMode;

    void UpdateDetails();
    void SetControlVisible(void* pControl, int bVisible);
    void OnItemActivated(CGuiSender* pSender, int nEvent);
};

void CGuiQuestScreen::OnItemActivated(CGuiSender* pSender, int nEvent) {
    if (nEvent == 1 || nEvent == (int)&g_ConfirmEventToken) {
        m_nSelectedRow = pSender->m_pHost->GetListBox()->m_nSelectedIndex;
        if (m_nSubMode >= 0) {
            UpdateDetails();
        } else {
            SetControlVisible(&m_ListA, 0);
            SetControlVisible(&m_ListB, 0);
            m_Animator.PlayAnimation(0x79);
            m_ListC.SetSelection(0, 0);
            SetFocusedControl(&m_ListC, 0);
        }
    }
}
