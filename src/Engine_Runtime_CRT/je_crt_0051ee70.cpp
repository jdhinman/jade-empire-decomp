// Function: je_crt_0051ee70
// Address:  0x0051ee70 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:31:11.036Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ee70
/*
 * Notes:
 * Member function CGuiScrollBar::SetBounds(const SGuiRect* pRect, int nTrackParam, int nUpParam, int nDownParam) in the GUI scrollbar/slider widget subsystem (0x0051ee70, 172 bytes, __thiscall, 0x50-byte local frame, 0 branches).
 * 
 * Role and Algorithm:
 * Configures the bounding rectangle of a scrollbar container and lays out its up button, down button, and inner track region.
 * 1. Copies the 16-byte SGuiRect *pRect into this->m_Bounds (offset 0x04).
 * 2. Calls m_UpButton.SetLayout(&m_Bounds, nUpParam) (offset 0xA8, method 0x00528750) and m_DownButton.SetLayout(&m_Bounds, nDownParam) (offset 0x16C, method 0x00528750).
 * 3. Queries m_UpButton.GetRect() and m_DownButton.GetRect() (0x00526d20, returning 16-byte SGuiRect by hidden sret pointer), then computes the interior track rectangle via ComputeSliderTrackRect(&rTrack, m_UpButton.GetRect(), m_DownButton.GetRect()) (0x0051b6b0, __cdecl out-param).
 * 4. Passes rTrack and nTrackParam to m_Track.SetTrackBounds(rTrack, nTrackParam) (offset 0x230, method 0x00529b70).
 * 
 * Compiler Codegen Notes:
 * Five 16-byte SGuiRect stack slots (rTrack, rUp, rDown, and the two temporary GetRect() return buffers) account for the exact 0x50-byte local frame, with ComputeSliderTrackRect taking an explicit SGuiRect* output pointer rather than returning by value.
 */

struct SGuiRect {
    int left;
    int top;
    int right;
    int bottom;
};

extern void ComputeSliderTrackRect(SGuiRect* pOut, const SGuiRect& rRectA, const SGuiRect& rRectB);

class CGuiScrollButton {
public:
    unsigned char m_pad00[0xc4];

    void SetLayout(const SGuiRect* pParentRect, int nFlags);
    SGuiRect GetRect();
};

class CGuiScrollTrack {
public:
    void SetTrackBounds(const SGuiRect& rTrackRect, int nParam);
};

class CGuiScrollBar {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Bounds;
    unsigned char m_pad14[0x94];
    CGuiScrollButton m_UpButton;
    CGuiScrollButton m_DownButton;
    CGuiScrollTrack m_Track;

    void SetBounds(const SGuiRect* pRect, int nTrackParam, int nUpParam, int nDownParam);
};

void CGuiScrollBar::SetBounds(const SGuiRect* pRect, int nTrackParam, int nUpParam, int nDownParam) {
    m_Bounds = *pRect;
    m_UpButton.SetLayout(&m_Bounds, nUpParam);
    m_DownButton.SetLayout(&m_Bounds, nDownParam);

    SGuiRect rUp = m_UpButton.GetRect();
    SGuiRect rDown = m_DownButton.GetRect();
    SGuiRect rTrack;
    ComputeSliderTrackRect(&rTrack, m_UpButton.GetRect(), m_DownButton.GetRect());
    m_Track.SetTrackBounds(rTrack, nTrackParam);
}
