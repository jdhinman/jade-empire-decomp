// Function: je_crt_0054fed0
// Address:  0x0054fed0 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:09.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fed0
/*
 * Notes:
 * CGuiVideoPlayer::UpdatePlayback initializes the video decoder surface and begins playback if the decoder is not yet ready, or updates the current frame index and renders the video into the target rectangle when active.
 * 
 * Parameters: int nFrame (frame/timestamp value written to decoder +0x40; ret 4).
 * 
 * Key fields: CGuiVideoPlayer::m_pDecoder (+0x16B0, CVideoDecoder* with m_nFrame at +0x40), m_cRect (+0x16F0, 16-byte SVideoRect), and m_cSurface (+0x1CBC).
 * 
 * Algorithm: Calls m_pDecoder->IsReady(). If 0, binds &m_cSurface via BindSurface and calls Start() before returning. Otherwise snapshots cRect = m_cRect, writes m_pDecoder->m_nFrame = nFrame, and calls m_pDecoder->Render(1, cRect.left, cRect.top, cRect.right, cRect.bottom), passing the four rectangle coordinates as separate 32-bit integer parameters.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push ebx/ebp/edi inside the active playback branch, loads all four dwords of m_cRect into registers before pushing them in reverse order, and pushes 1 right before calling Render.
 */

struct SVideoRect {
    int left;
    int top;
    int right;
    int bottom;
};

class CVideoDecoder {
public:
    int m_nPad0[16];
    int m_nFrame;

    int IsReady();
    void BindSurface(void* pSurface);
    void Start();
    void Render(int bFlip, int nX, int nY, int nWidth, int nHeight);
};

class CGuiVideoPlayer {
public:
    int m_nPad0[1452];
    CVideoDecoder* m_pDecoder;
    int m_nPad1[15];
    SVideoRect m_cRect;
    int m_nPad2[367];
    int m_cSurface;

    void UpdatePlayback(int nFrame);
};

void CGuiVideoPlayer::UpdatePlayback(int nFrame) {
    if (!m_pDecoder->IsReady()) {
        m_pDecoder->BindSurface(&m_cSurface);
        m_pDecoder->Start();
    } else {
        SVideoRect cRect = m_cRect;
        m_pDecoder->m_nFrame = nFrame;
        m_pDecoder->Render(1, cRect.left, cRect.top, cRect.right, cRect.bottom);
    }
}
