// Function: je_crt_00541da0
// Address:  0x00541da0 (433 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:55:01.312Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00541da0
/*
 * Notes:
 * CGuiStyleScreen::SetAlpha (VA 0x00541da0, 433 B, Engine_Runtime_CRT.cpp / GUI screen subsystem) updates the target opacity of a style/ability selection screen, either fading all 10 primary and secondary slot controls over 0.5 seconds or immediately snapping 9 embedded inline slot controls when instant GUI alpha mode is enabled.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiStyleScreen* containing:
 *   - +0x0128: m_headerAnim (CGuiAnimChannel)
 *   - +0x04b4: m_aPrimary (CExoArrayList<CGuiStyleSlot>, 0x1f0-byte elements with m_anim at +0xac and m_fAlpha at +0xfc)
 *   - +0x04c0: m_aSecondary (CExoArrayList<CGuiStyleSlot>, same 0x1f0-byte layout)
 *   - +0x04cc: m_aInlineSlots[9] (embedded array of 9 CGuiStyleSlot controls whose m_fAlpha fields lie at +0x5c8 through +0x1548, stride 0x1f0)
 *   - +0x1844: m_nSelectedIndex (int)
 *   - +0x18ec: m_fTargetAlpha (float)
 * - fAlpha (float, [esp+0x4]): target alpha value.
 * 
 * Algorithm & Side Effects:
 * 1. Stores m_fTargetAlpha = fAlpha.
 * 2. Checks global flag g_bInstantGuiAlpha (0x76cbe8). If zero, iterates i = 0..9 and queues a 0.5s fade key (step 0.05f, delay 0.0f, loop 1) on both m_aPrimary[i].m_anim and m_aSecondary[i].m_anim starting from each slot's current m_fAlpha; each subscript emits the standard exobase.h line 0x72b bounds assert.
 * 3. If g_bInstantGuiAlpha is nonzero, writes fAlpha directly to m_aInlineSlots[0..8].m_fAlpha (unrolled into 9 stores with 3-register rotation).
 * 4. Queues an immediate key on m_headerAnim (+0x128) and calls ApplySelectedItem(ResolveSlotItem(m_nSelectedIndex)) to refresh the highlighted entry.
 * 
 * Modding & Codegen Notes:
 * Modders can toggle g_bInstantGuiAlpha (0x76cbe8) to disable slot fade transitions or adjust the 0.5f fade duration / 0.05f step parameters. MSVC 7.1 fully unrolls the 9-element embedded-array assignment and lowers the 10-element loop's index/byte-offset induction pair cleanly.
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, int nFlag);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;
extern int g_bInstantGuiAlpha;

class CGuiAnimChannel {
public:
    void AddFloatKey(float fStart, float fEnd, float fStep, float fDuration, float fDelay, int bLoop);
};

struct CGuiStyleSlot {
    unsigned char m_pad00[0xac];
    CGuiAnimChannel m_anim;           // +0xac
    unsigned char m_padad[0x4f];
    float m_fAlpha;                   // +0xfc
    unsigned char m_pad100[0xf0];     // total size 0x1f0
};

class CGuiStyleSlotArray {
public:
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    CGuiStyleSlot* m_pElements;       // +0x08

    __forceinline CGuiStyleSlot& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pApp->m_pAssert->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiStyleScreen {
public:
    unsigned char m_pad00[0x128];
    CGuiAnimChannel m_headerAnim;     // +0x128
    unsigned char m_pad129[0x38b];
    CGuiStyleSlotArray m_aPrimary;    // +0x4b4..+0x4bc
    CGuiStyleSlotArray m_aSecondary;  // +0x4c0..+0x4c8
    CGuiStyleSlot m_aInlineSlots[9];  // +0x4cc..+0x163b (m_fAlpha at +0x5c8..+0x1548)
    unsigned char m_pad163c[0x208];
    int m_nSelectedIndex;             // +0x1844
    unsigned char m_pad1848[0xa4];
    float m_fTargetAlpha;             // +0x18ec

    int ResolveSlotItem(int nIndex);
    void ApplySelectedItem(int nItem);
    void SetAlpha(float fAlpha);
};

void CGuiStyleScreen::SetAlpha(float fAlpha) {
    int i;
    m_fTargetAlpha = fAlpha;
    if (!g_bInstantGuiAlpha) {
        for (i = 0; i < 10; i++) {
            float fCur = m_aPrimary[i].m_fAlpha;
            m_aPrimary[i].m_anim.AddFloatKey(fCur, fAlpha, 0.05f, 0.5f, 0.0f, 1);
            fCur = m_aSecondary[i].m_fAlpha;
            m_aSecondary[i].m_anim.AddFloatKey(fCur, fAlpha, 0.05f, 0.5f, 0.0f, 1);
        }
    } else {
        m_aInlineSlots[0].m_fAlpha = fAlpha;
        m_aInlineSlots[1].m_fAlpha = fAlpha;
        m_aInlineSlots[2].m_fAlpha = fAlpha;
        m_aInlineSlots[3].m_fAlpha = fAlpha;
        m_aInlineSlots[4].m_fAlpha = fAlpha;
        m_aInlineSlots[5].m_fAlpha = fAlpha;
        m_aInlineSlots[6].m_fAlpha = fAlpha;
        m_aInlineSlots[7].m_fAlpha = fAlpha;
        m_aInlineSlots[8].m_fAlpha = fAlpha;
    }
    m_headerAnim.AddFloatKey(fAlpha, fAlpha, 1.0f, 0.0f, 0.0f, 1);
    int nSel = ResolveSlotItem(m_nSelectedIndex);
    ApplySelectedItem(nSel);
}
