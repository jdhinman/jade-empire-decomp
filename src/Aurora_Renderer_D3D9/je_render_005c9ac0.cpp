// Function: je_render_005c9ac0
// Address:  0x005c9ac0 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:42:59.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9ac0
/*
 * Notes:
 * Synchronizes the active Direct3D 9 transform state(s) on the global IDirect3DDevice9 from the corresponding ID3DXMatrixStack top matrix for the requested matrix mode, temporarily setting and then restoring g_nMatrixMode (0x0075d3c8).
 * 
 * Globals & COM Interfaces:
 * - g_nMatrixMode (0x0075d3c8): current matrix stack mode (saved in edi before switch and restored before returning).
 * - g_pD3DDevice (0x0076f4f8): IDirect3DDevice9* (SetTransform at vtable+0xB0, GetTexture at vtable+0x100).
 * - g_pProjMatrixStack (0x0076f614), g_pViewMatrixStack (0x0076f71c), g_pWorldMatrixStack (0x0076f4fc), g_pTexMatrixStack (0x0076f718): ID3DXMatrixStack* instances (GetTop at vtable+0x44).
 * 
 * Switch Modes (4-entry jump table at 0x005c9c88):
 * - Case 0 (Projection): calls SetTransform(D3DTS_PROJECTION [3], g_pProjMatrixStack->GetTop()).
 * - Case 1 (View): calls SetTransform(D3DTS_VIEW [2], g_pViewMatrixStack->GetTop()).
 * - Case 2 (World): calls SetTransform(D3DTS_WORLD [0x100], g_pWorldMatrixStack->GetTop()).
 * - Case 3 (Texture stages 0..3): queries GetTexture(0..3, &pTex0..3); for each stage with a non-null bound IDirect3DBaseTexture9*, applies SetTransform(D3DTS_TEXTURE0 + stage [0x10..0x13], g_pTexMatrixStack->GetTop()) and calls pTexN->Release() (vtable+0x08) to release the GetTexture reference.
 * - Out-of-range modes (> 3): skip the switch via unsigned ja and restore g_nMatrixMode.
 * 
 * Compiler Codegen Notes:
 * - Ordering the switch cases as 2, 1, 3, 0 reproduces the exact binary block layout and causes MSVC 7.1 to tail-merge the final SetTransform call across cases 2, 1, and 0 while giving case 3 its own epilogue.
 */

struct D3DMATRIX {
    float m[4][4];
};

struct IDirect3DBaseTexture9 {
    virtual long __stdcall QueryInterface(void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0; // +0x08
};

struct ID3DXMatrixStack {
    virtual long __stdcall VFunc00() = 0;
    virtual long __stdcall VFunc01() = 0;
    virtual long __stdcall VFunc02() = 0;
    virtual long __stdcall VFunc03() = 0;
    virtual long __stdcall VFunc04() = 0;
    virtual long __stdcall VFunc05() = 0;
    virtual long __stdcall VFunc06() = 0;
    virtual long __stdcall VFunc07() = 0;
    virtual long __stdcall VFunc08() = 0;
    virtual long __stdcall VFunc09() = 0;
    virtual long __stdcall VFunc10() = 0;
    virtual long __stdcall VFunc11() = 0;
    virtual long __stdcall VFunc12() = 0;
    virtual long __stdcall VFunc13() = 0;
    virtual long __stdcall VFunc14() = 0;
    virtual long __stdcall VFunc15() = 0;
    virtual long __stdcall VFunc16() = 0;
    virtual D3DMATRIX* __stdcall GetTop() = 0; // +0x44
};

struct IDirect3DDevice9 {
    virtual long __stdcall VFunc00() = 0;
    virtual long __stdcall VFunc01() = 0;
    virtual long __stdcall VFunc02() = 0;
    virtual long __stdcall VFunc03() = 0;
    virtual long __stdcall VFunc04() = 0;
    virtual long __stdcall VFunc05() = 0;
    virtual long __stdcall VFunc06() = 0;
    virtual long __stdcall VFunc07() = 0;
    virtual long __stdcall VFunc08() = 0;
    virtual long __stdcall VFunc09() = 0;
    virtual long __stdcall VFunc10() = 0;
    virtual long __stdcall VFunc11() = 0;
    virtual long __stdcall VFunc12() = 0;
    virtual long __stdcall VFunc13() = 0;
    virtual long __stdcall VFunc14() = 0;
    virtual long __stdcall VFunc15() = 0;
    virtual long __stdcall VFunc16() = 0;
    virtual long __stdcall VFunc17() = 0;
    virtual long __stdcall VFunc18() = 0;
    virtual long __stdcall VFunc19() = 0;
    virtual long __stdcall VFunc20() = 0;
    virtual long __stdcall VFunc21() = 0;
    virtual long __stdcall VFunc22() = 0;
    virtual long __stdcall VFunc23() = 0;
    virtual long __stdcall VFunc24() = 0;
    virtual long __stdcall VFunc25() = 0;
    virtual long __stdcall VFunc26() = 0;
    virtual long __stdcall VFunc27() = 0;
    virtual long __stdcall VFunc28() = 0;
    virtual long __stdcall VFunc29() = 0;
    virtual long __stdcall VFunc30() = 0;
    virtual long __stdcall VFunc31() = 0;
    virtual long __stdcall VFunc32() = 0;
    virtual long __stdcall VFunc33() = 0;
    virtual long __stdcall VFunc34() = 0;
    virtual long __stdcall VFunc35() = 0;
    virtual long __stdcall VFunc36() = 0;
    virtual long __stdcall VFunc37() = 0;
    virtual long __stdcall VFunc38() = 0;
    virtual long __stdcall VFunc39() = 0;
    virtual long __stdcall VFunc40() = 0;
    virtual long __stdcall VFunc41() = 0;
    virtual long __stdcall VFunc42() = 0;
    virtual long __stdcall VFunc43() = 0;
    virtual long __stdcall SetTransform(int nState, const D3DMATRIX* pMatrix) = 0; // +0xB0
    virtual long __stdcall VFunc45() = 0;
    virtual long __stdcall VFunc46() = 0;
    virtual long __stdcall VFunc47() = 0;
    virtual long __stdcall VFunc48() = 0;
    virtual long __stdcall VFunc49() = 0;
    virtual long __stdcall VFunc50() = 0;
    virtual long __stdcall VFunc51() = 0;
    virtual long __stdcall VFunc52() = 0;
    virtual long __stdcall VFunc53() = 0;
    virtual long __stdcall VFunc54() = 0;
    virtual long __stdcall VFunc55() = 0;
    virtual long __stdcall VFunc56() = 0;
    virtual long __stdcall VFunc57() = 0;
    virtual long __stdcall VFunc58() = 0;
    virtual long __stdcall VFunc59() = 0;
    virtual long __stdcall VFunc60() = 0;
    virtual long __stdcall VFunc61() = 0;
    virtual long __stdcall VFunc62() = 0;
    virtual long __stdcall VFunc63() = 0;
    virtual long __stdcall GetTexture(unsigned long nStage, IDirect3DBaseTexture9** ppTexture) = 0; // +0x100
};

extern int g_nMatrixMode;
extern IDirect3DDevice9* g_pD3DDevice;
extern ID3DXMatrixStack* g_pProjMatrixStack;
extern ID3DXMatrixStack* g_pViewMatrixStack;
extern ID3DXMatrixStack* g_pWorldMatrixStack;
extern ID3DXMatrixStack* g_pTexMatrixStack;

void SyncD3DMatrixStack(int nMode) {
    int nPrevMode = g_nMatrixMode;
    g_nMatrixMode = nMode;

    switch (nMode) {
    case 2:
        g_pD3DDevice->SetTransform(0x100, g_pWorldMatrixStack->GetTop());
        break;
    case 1:
        g_pD3DDevice->SetTransform(2, g_pViewMatrixStack->GetTop());
        break;
    case 3: {
        IDirect3DBaseTexture9* pTex0 = 0;
        IDirect3DBaseTexture9* pTex1 = 0;
        IDirect3DBaseTexture9* pTex2 = 0;
        IDirect3DBaseTexture9* pTex3 = 0;

        g_pD3DDevice->GetTexture(0, &pTex0);
        g_pD3DDevice->GetTexture(1, &pTex1);
        g_pD3DDevice->GetTexture(2, &pTex2);
        g_pD3DDevice->GetTexture(3, &pTex3);

        if (pTex0) {
            g_pD3DDevice->SetTransform(0x10, g_pTexMatrixStack->GetTop());
            pTex0->Release();
        }
        if (pTex1) {
            g_pD3DDevice->SetTransform(0x11, g_pTexMatrixStack->GetTop());
            pTex1->Release();
        }
        if (pTex2) {
            g_pD3DDevice->SetTransform(0x12, g_pTexMatrixStack->GetTop());
            pTex2->Release();
        }
        if (pTex3) {
            g_pD3DDevice->SetTransform(0x13, g_pTexMatrixStack->GetTop());
            pTex3->Release();
        }
        break;
    }
    case 0:
        g_pD3DDevice->SetTransform(3, g_pProjMatrixStack->GetTop());
        break;
    }

    g_nMatrixMode = nPrevMode;
}
