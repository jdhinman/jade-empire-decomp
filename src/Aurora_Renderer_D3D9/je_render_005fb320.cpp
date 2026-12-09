// Function: je_render_005fb320
// Address:  0x005fb320 (1019 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:40:21.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fb320
/*
 * Notes:
 * CAurObject::Render submits a renderable Aurora scene object and its optional motion-blur ghost trail to the D3D9 renderer in Aurora_Renderer_D3D9.cpp.
 * 
 * Object layout (this in ECX, 0 stack args):
 * - Vtable slots: ClearFlag (+0x5C), HasFlag (+0x60), SetAlpha (+0x114), GetAlpha (+0x240).
 * - Fields: m_pRootPart (+0x6C, CAurPart* with virtual HasSkin at +0x74), m_vPos (+0x78, CVec3), m_qOrient (+0x84, Quaternion), m_vPrevPos (+0x94), m_qPrevOrient (+0xA0), m_vBlurPos[4] (+0xB0), m_qBlurOrient[4] (+0xE0), m_nNumBlurFrames (+0x120), m_fAlpha (+0x140), m_fScale (+0x238), m_vAmbientColor (+0x250), m_vDiffuseColor (+0x25C), and m_fGlowScale (+0x278).
 * 
 * Algorithm and side effects:
 * When m_nNumBlurFrames >= 0 and g_bMotionBlurEnabled is set, computes vDelta = m_vPrevPos - m_vPos; if VecLengthSq(&vDelta) > 0.0625f, normalizes vDelta, populates four interpolated trail poses at offsets i * 0.25f, and sets m_nNumBlurFrames = 3 (else 0). If m_pRootPart is null, flag 0x8000000 is clear, or GetAlpha() == 0.0f, it only snapshots m_vPos/m_qOrient into m_vPrevPos/m_qPrevOrient and returns. Otherwise increments g_nRenderedObjects, clears flag 0x200000, uploads ambient/diffuse colors (slots 6 and 7), swaps g_fGlowScale, renders any active blur trail back-to-front with Z-write disabled and fading alpha ((4 - i) * 0.13f + 0.01f) * fSavedAlpha, restores alpha and Z-write, renders the main pose (applying uniform scale when m_fScale bits != 0x3f800000), restores g_fGlowScale, and saves pose history.
 * 
 * Codegen notes:
 * Using a do-while loop for the 4-frame trail fill prevents MSVC 7.1 constant-trip unrolling, while writing if (m_nNumBlurFrames != 0 && m_nNumBlurFrames > 0) induces CSE load/test scheduling (mov eax, [esi+0x120]; test eax, eax) prior to the deferred add esp, 0x28 cleanup.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;
    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    CVec3 operator-(const CVec3& rhs) const { return CVec3(x - rhs.x, y - rhs.y, z - rhs.z); }
    CVec3 operator+(const CVec3& rhs) const { return CVec3(x + rhs.x, y + rhs.y, z + rhs.z); }
    CVec3 operator*(float s) const { return CVec3(x * s, y * s, z * s); }
    void Normalize();
};

struct IDirect3DDevice9 {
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
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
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
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual int __stdcall SetRenderState(uint32_t nState, uint32_t nValue) = 0; // +0xE4
};

struct CDx9Renderer {
    uint8_t m_pad00[0x5E8];
    IDirect3DDevice9* m_pDevice; // +0x5E8
};

struct CAurPart {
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
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual int HasSkin() = 0; // +0x74
};

extern uint8_t g_bMotionBlurEnabled;
extern uint32_t g_nRenderedObjects;
extern float g_fGlowScale;
extern CDx9Renderer* g_pDx9Renderer;
extern uint32_t g_nZWriteEnable;

extern "C" {
float VecLengthSq(const CVec3* pVec);
void SetMaterialColor(int nSlot, float r, float g, float b, float a);
void Dx9CheckError(int nResult, const char* sFile, int nLine);
void PushWorldMatrix();
void PopWorldMatrix();
void TransformWorldMatrix(const CVec3* pPos, const Quaternion* pOrient);
void ScaleWorldMatrix(float fX, float fY, float fZ);
}

#define DX9_SET_ZWRITE(val) do { \
    int _hr = g_pDx9Renderer->m_pDevice->SetRenderState(14, (val)); \
    Dx9CheckError(_hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f); \
    g_nZWriteEnable = (val); \
} while (0)

struct CAurObject {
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
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void ClearFlag(uint32_t nFlag) = 0; // +0x5C
    virtual bool HasFlag(uint32_t nFlag) = 0;   // +0x60
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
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
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void SetAlpha(float fAlpha) = 0;    // +0x114
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1BC() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C4() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1CC() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D4() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1DC() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E4() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1EC() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F4() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc1FC() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc204() = 0;
    virtual void VFunc208() = 0;
    virtual void VFunc20C() = 0;
    virtual void VFunc210() = 0;
    virtual void VFunc214() = 0;
    virtual void VFunc218() = 0;
    virtual void VFunc21C() = 0;
    virtual void VFunc220() = 0;
    virtual void VFunc224() = 0;
    virtual void VFunc228() = 0;
    virtual void VFunc22C() = 0;
    virtual void VFunc230() = 0;
    virtual void VFunc234() = 0;
    virtual void VFunc238() = 0;
    virtual void VFunc23C() = 0;
    virtual float GetAlpha() = 0;               // +0x240

    uint8_t m_pad04[0x68];
    CAurPart* m_pRootPart;                      // +0x6C
    uint8_t m_pad70[0x08];
    CVec3 m_vPos;                               // +0x78
    Quaternion m_qOrient;                       // +0x84
    CVec3 m_vPrevPos;                           // +0x94
    Quaternion m_qPrevOrient;                   // +0xA0
    CVec3 m_vBlurPos[4];                        // +0xB0
    Quaternion m_qBlurOrient[4];                // +0xE0
    int m_nNumBlurFrames;                       // +0x120
    uint8_t m_pad124[0x1C];
    float m_fAlpha;                             // +0x140
    uint8_t m_pad144[0xF4];
    union {
        float m_fScale;                         // +0x238
        uint32_t m_nScaleBits;
    };
    uint8_t m_pad23C[0x14];
    CVec3 m_vAmbientColor;                      // +0x250
    CVec3 m_vDiffuseColor;                      // +0x25C
    uint8_t m_pad268[0x10];
    float m_fGlowScale;                         // +0x278

    void RenderPart(CAurPart* pPart, int nFlag, bool bSkinned);
    void Render();
};

void CAurObject::Render() {
    if (m_nNumBlurFrames >= 0 && g_bMotionBlurEnabled != 0) {
        CVec3 vDelta = m_vPrevPos - m_vPos;
        if (VecLengthSq(&vDelta) > 0.0625f) {
            vDelta.Normalize();
            int i = 0;
            do {
                m_vBlurPos[i] = (vDelta * ((float)i * 0.25f)) + m_vPos;
                m_qBlurOrient[i] = m_qOrient;
                i++;
            } while (i < 4);
            m_nNumBlurFrames = 3;
        } else {
            m_nNumBlurFrames = 0;
        }
    }

    if (m_pRootPart != 0 && HasFlag(0x8000000) && GetAlpha() != 0.0f) {
        g_nRenderedObjects++;
        ClearFlag(0x200000);
        SetMaterialColor(6, m_vAmbientColor.x, m_vAmbientColor.y, m_vAmbientColor.z, 1.0f);
        SetMaterialColor(7, m_vDiffuseColor.x, m_vDiffuseColor.y, m_vDiffuseColor.z, 1.0f);

        float fSavedGlow = g_fGlowScale;
        g_fGlowScale = m_fGlowScale;

        if (m_nNumBlurFrames != 0 && m_nNumBlurFrames > 0) {
            float fSavedAlpha = m_fAlpha;
            DX9_SET_ZWRITE(0);

            for (int i = m_nNumBlurFrames; i >= 0; i--) {
                SetAlpha(((float)(4 - i) * 0.13f + 0.01f) * fSavedAlpha);
                PushWorldMatrix();
                TransformWorldMatrix(&m_vBlurPos[i], &m_qBlurOrient[i]);
                if (m_nScaleBits != 0x3f800000) {
                    ScaleWorldMatrix(m_fScale, m_fScale, m_fScale);
                }
                RenderPart(m_pRootPart, 0, m_pRootPart->HasSkin() != 0);
                PopWorldMatrix();
            }

            SetAlpha(fSavedAlpha);
            DX9_SET_ZWRITE(1);
        }

        PushWorldMatrix();
        TransformWorldMatrix(&m_vPos, &m_qOrient);
        if (m_nScaleBits != 0x3f800000) {
            ScaleWorldMatrix(m_fScale, m_fScale, m_fScale);
        }
        RenderPart(m_pRootPart, 0, m_pRootPart->HasSkin() != 0);
        g_fGlowScale = fSavedGlow;
        m_vPrevPos = m_vPos;
        m_qPrevOrient = m_qOrient;
        PopWorldMatrix();
    } else {
        m_vPrevPos = m_vPos;
        m_qPrevOrient = m_qOrient;
    }
}
