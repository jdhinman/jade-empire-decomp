// Function: je_render_0061b6c0
// Address:  0x0061b6c0 (1699 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T04:17:46.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061b6c0
/*
 * Notes:
 * CProceduralWaterTexture::Update (0x0061b6c0) runs the per-frame procedural water ripple simulation and texture upload pipeline for animated water surfaces in Aurora_Renderer_D3D9.cpp.
 * 
 * Execution pipeline:
 * 1. Frame deduplication and half-rate throttling: Skips work if m_nLastFrame (+0x08) equals g_nCurrentFrame (0x76ec5c). Otherwise records the frame and only executes the simulation when m_nSkipCounter (+0x64) is even, cycling m_nPhaseIndex (+0x68) modulo 3 and resetting m_nSkipCounter before incrementing it at exit.
 * 2. Time step and directional 3x3 wave kernel: Clamps g_fFrameDeltaTime (0x75ecd0) to 0.04s, multiplies by m_fSpeedScale (+0x18) and global g_fWaterTimeScale (0x75f32c), and advances wave phase angles m_fWaveAngleA (+0x4c) and m_fWaveAngleB (+0x50) using degree speeds m_fWaveSpeedA/B (+0x54/+0x58) wrapped at 2*PI. Uses the 32-entry FastSinLUT (0x5f3440) to modulate the four diagonal weights of a 3x3 spring kernel at 45/135/225/315 degrees around the unit axial weights.
 * 3. Spring-mass integration and raindrop impulse: Integrates each cell of the toroidal height grid m_pHeightCurr (+0x40, neutral height 127.0) with velocity m_pVelocity (+0x48), 0.025 damping, and midpoint Verlet integration into m_pHeightNext (+0x44). If g_bWaterRandomDrops (0x75f330) is nonzero, injects a random impulse [0..126] at a random cell.
 * 4. Clamping, upsampling, and GPU upload: Copies m_pHeightNext + 127 back to m_pHeightCurr, clamping to [40, 215] and zeroing velocity on clamp. Bilinearly upsamples via BilinearSampleGrid (0x61a250) into 8-bit m_pHeightBytes (+0x5c), post-processes with ProcessHeightMap (0x619c80), optionally converts to a bump/normal map via virtual ConvertBumpMap (vtable+0x14) when m_bUseCustomBumpConvert (+0x0c) is set or GenerateNormalMap (0x61b290, freed after upload), and uploads via m_pTexture->UploadData (vtable+0xd4).
 * 
 * Modding notes: Adjusting g_fWaterTimeScale (0x75f32c) globally scales procedural ripple speed across all water surfaces, while setting g_bWaterRandomDrops (0x75f330) to 0 disables random ripple perturbations.
 */

#include "je_common.h"
#include <stdlib.h>

extern uint32_t g_nCurrentFrame;
extern float g_fFrameDeltaTime;
extern float g_fWaterTimeScale;
extern int32_t g_bWaterRandomDrops;

extern float FastSinLUT(float fAngle);
extern float BilinearSampleGrid(float* pGrid, float fU, float fV, int32_t nWidth, int32_t nHeight);
extern void ProcessHeightMap(uint8_t* pData, int32_t nWidth, int32_t nHeight);

struct CWaterTextureTarget {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual int32_t GetWidth();
    virtual int32_t GetHeight();
    virtual int32_t GetFormatType();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Vcc();
    virtual void Vd0();
    virtual void UploadData(int32_t bFlag, uint8_t* pData);
};

struct CProceduralWaterTexture {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual uint8_t* ConvertBumpMap(uint8_t* pHeightData);

    CWaterTextureTarget* m_pTexture;     // +0x04
    uint32_t m_nLastFrame;               // +0x08
    int32_t m_bUseCustomBumpConvert;     // +0x0c
    uint32_t m_pad10[2];                 // +0x10..0x14
    float m_fSpeedScale;                 // +0x18
    uint32_t m_pad1c[7];                 // +0x1c..0x34
    int32_t m_nGridWidth;                // +0x38
    int32_t m_nGridHeight;               // +0x3c
    float* m_pHeightCurr;                // +0x40
    float* m_pHeightNext;                // +0x44
    float* m_pVelocity;                  // +0x48
    float m_fWaveAngleA;                 // +0x4c
    float m_fWaveAngleB;                 // +0x50
    float m_fWaveSpeedA;                 // +0x54
    float m_fWaveSpeedB;                 // +0x58
    uint8_t* m_pHeightBytes;             // +0x5c
    uint32_t m_pad60;                    // +0x60
    int32_t m_nSkipCounter;              // +0x64
    int32_t m_nPhaseIndex;               // +0x68

    uint8_t* GenerateNormalMap(uint8_t* pHeightData, int32_t nFlags);
    void Update();
};

void CProceduralWaterTexture::Update() {
    if (m_nLastFrame == g_nCurrentFrame) {
        return;
    }
    m_nLastFrame = g_nCurrentFrame;

    if ((m_nSkipCounter % 2) == 0) {
        m_nPhaseIndex = (m_nPhaseIndex + 1) % 3;
        m_nSkipCounter = 0;

        float fDt = (g_fFrameDeltaTime < 0.04f ? g_fFrameDeltaTime : 0.04f) * m_fSpeedScale * g_fWaterTimeScale;
        int32_t nGridSize = m_nGridWidth;
        int32_t nGridH = m_nGridWidth;

        m_fWaveAngleA += fDt * m_fWaveSpeedA * 0.017453292f;
        if (m_fWaveAngleA > 6.2831855f) {
            m_fWaveAngleA -= 6.2831855f;
        }
        m_fWaveAngleB += fDt * m_fWaveSpeedB * 0.017453292f;
        if (m_fWaveAngleB > 6.2831855f) {
            m_fWaveAngleB -= 6.2831855f;
        }

        float fAmp = FastSinLUT(m_fWaveAngleA) * 0.25f + 0.2f;
        float fDir = FastSinLUT(m_fWaveAngleB);

        float aKernel[3][3];
        aKernel[0][1] = 1.0f;
        aKernel[1][0] = 1.0f;
        aKernel[1][1] = 0.0f;
        aKernel[1][2] = 1.0f;
        aKernel[2][1] = 1.0f;
        aKernel[0][0] = FastSinLUT(fDir - 0.78539819f) * fAmp + 0.5f;
        aKernel[0][2] = FastSinLUT(fDir - 2.3561945f) * fAmp + 0.5f;
        aKernel[2][2] = FastSinLUT(fDir - 3.9269907f) * fAmp + 0.5f;
        aKernel[2][0] = FastSinLUT(fDir - 5.497787f) * fAmp + 0.5f;

        int32_t nTexW = m_pTexture->GetWidth();
        float fScaleY = (float)m_nGridHeight / (float)m_pTexture->GetHeight();
        float fScaleX = (float)m_nGridWidth / (float)m_pTexture->GetWidth();

        int32_t x, y;
        for (y = 0; y < nGridH; y++) {
            for (x = 0; x < nGridSize; x++) {
                float fForce = 0.0f;
                float fVel = m_pVelocity[y * nGridSize + x];
                float fCenter = m_pHeightCurr[y * nGridSize + x] - 127.0f;

                for (int32_t ky = 0; ky < 3; ky++) {
                    for (int32_t kx = 0; kx < 3; kx++) {
                        int32_t ny = (y + nGridSize - 1 + ky) % nGridSize;
                        int32_t nx = (x + nGridSize - 1 + kx) % nGridSize;
                        float fDiff;
                        if (ky == 1 && kx == 1) {
                            fDiff = fCenter;
                        } else {
                            fDiff = -((m_pHeightCurr[ny * nGridSize + nx] - 127.0f) - fCenter);
                        }
                        fForce -= fDiff * aKernel[ky][kx];
                    }
                }

                float fAccel = fForce - fVel * 0.025f;
                float fHalfDv = fAccel * fDt * 0.5f;
                m_pVelocity[y * nGridSize + x] = fVel + fAccel * fDt;
                m_pHeightNext[y * nGridSize + x] = fCenter + (fVel + fHalfDv) * fDt;
            }
        }

        if (g_bWaterRandomDrops != 0) {
            int32_t ry = rand() % nGridSize;
            int32_t rx = rand() % nGridSize;
            int32_t nDrop = rand() % 127;
            m_pVelocity[ry * nGridSize + rx] += (float)nDrop;
        }

        for (y = 0; y < nGridSize; y++) {
            for (x = 0; x < nGridSize; x++) {
                float fVal = m_pHeightNext[y * nGridSize + x] + 127.0f;
                if (fVal < 40.0f) {
                    fVal = 40.0f;
                    m_pVelocity[y * nGridSize + x] = 0.0f;
                } else if (fVal > 215.0f) {
                    fVal = 215.0f;
                    m_pVelocity[y * nGridSize + x] = 0.0f;
                }
                m_pHeightCurr[y * nGridSize + x] = fVal;
            }
        }

        for (y = 0; y < m_pTexture->GetHeight(); y++) {
            float fV = (float)y * fScaleY;
            for (x = 0; x < nTexW; x++) {
                float fU = (float)x * fScaleX;
                (m_pHeightBytes + y * nTexW)[x] = (uint8_t)BilinearSampleGrid(
                    m_pHeightCurr, fU, fV, m_nGridWidth, m_nGridHeight);
            }
        }

        ProcessHeightMap(m_pHeightBytes, m_pTexture->GetWidth(), m_pTexture->GetHeight());

        uint8_t* pUploadData = m_pHeightBytes;
        bool bFreeUploadData = false;
        if (m_pTexture->GetFormatType() != 1) {
            if (m_bUseCustomBumpConvert != 0) {
                pUploadData = ConvertBumpMap(m_pHeightBytes);
            } else {
                pUploadData = GenerateNormalMap(m_pHeightBytes, 0);
                bFreeUploadData = true;
            }
        }
        m_pTexture->UploadData(1, pUploadData);
        if (bFreeUploadData) {
            free(pUploadData);
        }
        m_nSkipCounter++;
    } else {
        m_nSkipCounter++;
    }
}
