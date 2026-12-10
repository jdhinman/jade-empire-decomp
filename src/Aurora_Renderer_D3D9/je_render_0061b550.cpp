// Function: je_render_0061b550
// Address:  0x0061b550 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:59:44.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061b550
/*
 * Notes:
 * CProceduralTexture::UpdateAnimation advances a procedural animated texture once per render frame, cross-fading between consecutive generated 8-bit frames and uploading the converted pixels to its CAurTexture target (+0x04). It guards against redundant updates by comparing m_nLastFrameId (+0x08) against g_nRenderFrameId. Computing nPixelCount = dim * dim via GetDimension() (vtable +0x68), it clamps g_fFrameDeltaTime to 1.0e10f, scales by g_fAnimTimeScale * 4.0f, and accumulates into m_fBlendPhase (+0x40). Whenever m_fBlendPhase exceeds 1.0f, it copies m_pNextFrame (+0x3c) into m_pPrevFrame (+0x38) via inlined memcpy, generates a fresh frame via GenerateNextFrame (vtable +0x1c), and wraps m_fBlendPhase below 1.0f in a subtraction loop. It then allocates a temporary pixel buffer, linearly interpolates each texel using (1.0f - m_fBlendPhase) and m_fBlendPhase, invokes BeginUpdate (+0x54), converts via ApplyCustomFilter (+0x14) or ConvertDefaultFormat, frees the blend buffer, uploads via UploadData(1, pUpload) (+0xd4), and deletes the converted buffer when heap-allocated by the default path.
 */

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned int nBytes);

extern unsigned int g_nRenderFrameId;
extern float g_fFrameDeltaTime;
extern float g_fAnimTimeScale;

struct CAurTexture {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void BeginUpdate() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual int GetDimension() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void UploadData(int bFlag, unsigned char* pPixels) = 0;
};

struct CProceduralTexture {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual unsigned char* ApplyCustomFilter(unsigned char* pBuffer) = 0;
    virtual void VFunc18() = 0;
    virtual void GenerateNextFrame(unsigned char* pBuffer, int nDim) = 0;

    CAurTexture* m_pTexture;
    unsigned int m_nLastFrameId;
    int m_bUseCustomFilter;
    unsigned int m_pad10[10];
    unsigned char* m_pPrevFrame;
    unsigned char* m_pNextFrame;
    float m_fBlendPhase;

    unsigned char* ConvertDefaultFormat(unsigned char* pBuffer, int nMode);
    void UpdateAnimation();
};

void CProceduralTexture::UpdateAnimation() {
    if (m_nLastFrameId == g_nRenderFrameId) {
        return;
    }
    m_nLastFrameId = g_nRenderFrameId;
    int nPixelCount = m_pTexture->GetDimension() * m_pTexture->GetDimension();
    float fDt = (g_fFrameDeltaTime < 1.0e10f) ? g_fFrameDeltaTime : 1.0e10f;
    m_fBlendPhase += fDt * g_fAnimTimeScale * 4.0f;
    if (m_fBlendPhase > 1.0f) {
        memcpy(m_pPrevFrame, m_pNextFrame, nPixelCount);
        GenerateNextFrame(m_pNextFrame, m_pTexture->GetDimension());
        while (m_fBlendPhase >= 1.0f) {
            m_fBlendPhase -= 1.0f;
        }
    }
    unsigned char* pBlended = new unsigned char[nPixelCount];
    for (int i = 0; i < nPixelCount; ++i) {
        pBlended[i] = (unsigned char)((float)m_pPrevFrame[i] * (1.0f - m_fBlendPhase) + (float)m_pNextFrame[i] * m_fBlendPhase);
    }
    m_pTexture->BeginUpdate();
    bool bFreeConverted = false;
    unsigned char* pUpload;
    if (m_bUseCustomFilter != 0) {
        pUpload = ApplyCustomFilter(pBlended);
    } else {
        bFreeConverted = true;
        pUpload = ConvertDefaultFormat(pBlended, 0);
    }
    delete[] pBlended;
    m_pTexture->UploadData(1, pUpload);
    if (bFreeConverted) {
        delete[] pUpload;
    }
}
