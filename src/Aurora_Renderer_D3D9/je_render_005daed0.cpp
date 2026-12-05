// Function: je_render_005daed0
// Address:  0x005daed0 (664 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T01:57:11.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005daed0
/*
 * Notes:
 * SetupGuiQuadTextureTransform (0x005daed0, 664 bytes) configures quad UV corner remapping and the Direct3D/Aurora texture matrix stack (g_nMatrixMode = 2 at 0x75d3c8) for rotated or flipped 2D GUI quads. It normalizes negative angles by adding 360 degrees, resets the texture matrix state (0x5c8f20) and loads identity (0x598cd0), then decodes horizontal/vertical flip bits (nFlipFlags & 0x0c) into base quad corner indices (0..3). When bCenterPivot is false and the rotation is an exact cardinal angle (0, 90, 180, or 270 degrees), it avoids modifying the texture matrix and simply writes the rotated corner index permutation directly into pCornerIndices[0..3]. For arbitrary angles or center-pivoted rotations, it writes the base flip permutation, looks up the active texture slot's pixel dimensions (m_nWidth at +4, m_nHeight at +6 in the 10-byte STextureSlotInfo table at 0x79df68 indexed by 0x79bf60), computes the UV pivot (either (fU + fWidth*0.5, 1.0 - (fV + fHeight*0.5)) or (0.5, 0.5)), and composes Translate(+pivot) * Scale(1/W, 1/H, 1) * RotateZ(angle * PI/180) * Scale(W, H, 1) * Translate(-pivot) so non-square textures rotate without aspect distortion.
 */

#include "je_common.h"

struct STextureSlotInfo {
    int16_t m_nField0;
    int16_t m_nField2;
    int16_t m_nWidth;   // +0x04
    int16_t m_nHeight;  // +0x06
    int16_t m_nField8;
};

extern int32_t g_nMatrixMode;
extern int16_t g_nActiveTextureSlot;
extern STextureSlotInfo g_aTextureSlots[];

void __cdecl ResetTextureMatrixState();
void __cdecl LoadIdentityMatrix();
void __cdecl TranslateMatrix(float x, float y, float z);
void __cdecl ScaleMatrix(float x, float y, float z);
void __cdecl RotateMatrix(float fAngleRad, float x, float y, float z);

void __stdcall SetupGuiQuadTextureTransform(
    int32_t* pCornerIndices,
    float fU,
    float fV,
    float fWidth,
    float fHeight,
    uint32_t nFlipFlags,
    float fAngleDeg,
    uint8_t bCenterPivot)
{
    if (fAngleDeg < 0.0f) {
        fAngleDeg += 360.0f;
    }

    g_nMatrixMode = 2;
    ResetTextureMatrixState();
    LoadIdentityMatrix();

    int32_t nC0, nC1, nC2, nC3;
    switch (nFlipFlags & 0x0c) {
        case 0:
            nC0 = 0; nC1 = 1; nC2 = 2; nC3 = 3;
            break;
        case 4:
            nC0 = 1; nC1 = 0; nC2 = 3; nC3 = 2;
            break;
        case 8:
            nC0 = 3; nC1 = 2; nC2 = 1; nC3 = 0;
            break;
        default:
            nC0 = 2; nC1 = 3; nC2 = 0; nC3 = 1;
            break;
    }

    if (!bCenterPivot) {
        if (fAngleDeg == 0.0f) {
            pCornerIndices[0] = nC0;
            pCornerIndices[1] = nC1;
            pCornerIndices[2] = nC2;
            pCornerIndices[3] = nC3;
            return;
        }
        if (fAngleDeg == 90.0f) {
            pCornerIndices[nC0] = 1;
            pCornerIndices[nC1] = 2;
            pCornerIndices[nC2] = 3;
            pCornerIndices[nC3] = 0;
            return;
        }
        if (fAngleDeg == 180.0f) {
            pCornerIndices[nC0] = 2;
            pCornerIndices[nC1] = 3;
            pCornerIndices[nC2] = 0;
            pCornerIndices[nC3] = 1;
            return;
        }
        if (fAngleDeg == 270.0f) {
            pCornerIndices[nC0] = 3;
            pCornerIndices[nC1] = 0;
            pCornerIndices[nC2] = 1;
            pCornerIndices[nC3] = 2;
            return;
        }
    }

    pCornerIndices[0] = nC0;
    pCornerIndices[1] = nC1;
    pCornerIndices[2] = nC2;
    pCornerIndices[3] = nC3;

    STextureSlotInfo* pSlot = &g_aTextureSlots[g_nActiveTextureSlot];
    int32_t nTexW = pSlot->m_nWidth;
    int32_t nTexH = pSlot->m_nHeight;

    float fPivotX, fPivotY;
    if (!bCenterPivot) {
        fPivotX = fWidth * 0.5f + fU;
        fPivotY = 1.0f - (fHeight * 0.5f + fV);
    } else {
        fPivotX = 0.5f;
        fPivotY = 0.5f;
    }

    TranslateMatrix(fPivotX, fPivotY, 0.0f);
    ScaleMatrix(1.0f / (float)nTexW, 1.0f / (float)nTexH, 1.0f);
    RotateMatrix(fAngleDeg * 0.01745329238f, 0.0f, 0.0f, 1.0f);
    ScaleMatrix((float)nTexW, (float)nTexH, 1.0f);
    TranslateMatrix(-fPivotX, -fPivotY, 0.0f);
}
