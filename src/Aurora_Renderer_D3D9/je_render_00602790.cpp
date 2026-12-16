// Function: je_render_00602790
// Address:  0x00602790 (413 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:09:00.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602790
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp: sub_00602790 (VA 0x00602790, 413 bytes) is the per-frame update/render-pass eligibility gate (PrepareUpdate / QueryRenderPasses) called at the start of je_render_00610bd0 (AuroraRenderer::UpdateFrame). Calling convention: MSVC __thiscall (this in ECX, 5 stack arguments cleaned via ret 0x14: arg1 unused float/int context at [esp+0x0c], bool* outDoTick/pbColorPass at [esp+0x10], bool* outDoAnim/pbAuxPass at [esp+0x14], bool* outOverride/pbShadowPass at [esp+0x18], and bool* outPost/pbSpecularPass at [esp+0x1c]; returns bool in AL). Struct layout & callers/callees: on this, +0x44 points to the state/material descriptor (16-bit flag word at +0x50 tested on bits 0, 14, 6, and 3), +0x68 points to the parent/frame-state holder (frame/state ID int at +0x404, virtual IsVisible() at vtable +0x5c), +0x124 is an override counter/flag, +0x144 is the frame delta/opacity float (compared > 1e-6f), +0x1f8 is accumulated time/distance float (compared <= 24.0f global), +0x20c is the override/shadow pointer (non-null sets *outOverride), and +0x210 stores the cached frame/state ID. Virtual calls on this: +0x04 (GetMeshCategory), +0x48 (IsAlwaysLit), +0x60 (HasRenderFlag tested with bitmasks 0x800008 and 0x80000), and +0x120 (RequiresAuxPass). Edge cases & invariants: if parent (+0x68) is non-null, returns false immediately when m_nLastFrameId matches parent->m_nFrameId or when both !parent->IsVisible() and !GetMeshCategory(); if +0x44 is null, enables tick/anim/post and sets override from (+0x20c != 0). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: modeling the 16-bit descriptor flags at +0x50 as unsigned short bitfields accessed through unsigned char inline getters prevents VC7.1 from merging the four bit tests into a single bitmask test, reproducing the exact test BYTE PTR [eax+0x50],1 followed by mov ax,WORD PTR [eax+0x50] and separate shr/test checks on bits 14, 6, and 3; keeping float thresholds 24.0f (extern global) and 1e-6f in the short-circuiting bInRange expression yields exact x87 fld/fcomp/fnstsw ax/test ah,0x41 sequences.
 */

struct CMaterialDesc {
    unsigned char m_pad00[0x50];
    unsigned short m_bFlag0 : 1;
    unsigned short m_nPad1 : 2;
    unsigned short m_bFlag3 : 1;
    unsigned short m_nPad4 : 2;
    unsigned short m_bFlag6 : 1;
    unsigned short m_nPad7 : 7;
    unsigned short m_bFlag14 : 1;
    unsigned short m_nPad15 : 1;
    unsigned char GetFlag0() const { return (unsigned char)m_bFlag0; }
    unsigned char GetFlag14() const { return (unsigned char)m_bFlag14; }
    unsigned char GetFlag6() const { return (unsigned char)m_bFlag6; }
    unsigned char GetFlag3() const { return (unsigned char)m_bFlag3; }
};

class CRenderParent {
public:
    unsigned char m_pad04[0x400];
    int m_nFrameId;                   // +0x404

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual bool IsVisible();         // +0x5c
};

extern float g_fMaxDetailDistance;

class CRenderMeshNode {
public:
    unsigned char m_pad04[0x40];
    CMaterialDesc* m_pMaterial;       // +0x44
    unsigned char m_pad48[0x20];
    CRenderParent* m_pParent;         // +0x68
    unsigned char m_pad6c[0xb8];
    int m_nDynamicOverride;           // +0x124
    unsigned char m_pad128[0x1c];
    float m_fOpacity;                 // +0x144
    unsigned char m_pad148[0xb0];
    float m_fCameraDistance;          // +0x1f8
    unsigned char m_pad1fc[0x10];
    int m_nShadowCaster;              // +0x20c
    int m_nLastFrameId;               // +0x210

    virtual void VFunc00();
    virtual int GetMeshCategory();            // +0x04
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual bool IsAlwaysLit();               // +0x48
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual bool HasRenderFlag(unsigned int nFlag); // +0x60
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void VFunca8();
    virtual void VFuncac();
    virtual void VFuncb0();
    virtual void VFuncb4();
    virtual void VFuncb8();
    virtual void VFuncbc();
    virtual void VFuncc0();
    virtual void VFuncc4();
    virtual void VFuncc8();
    virtual void VFunccc();
    virtual void VFuncd0();
    virtual void VFuncd4();
    virtual void VFuncd8();
    virtual void VFuncdc();
    virtual void VFunce0();
    virtual void VFunce4();
    virtual void VFunce8();
    virtual void VFuncec();
    virtual void VFuncf0();
    virtual void VFuncf4();
    virtual void VFuncf8();
    virtual void VFuncfc();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10c();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11c();
    virtual bool RequiresAuxPass();           // +0x120

    bool QueryRenderPasses(int nPassContext, bool* pbColorPass, bool* pbAuxPass, bool* pbShadowPass, bool* pbSpecularPass);
};

bool CRenderMeshNode::QueryRenderPasses(int nPassContext, bool* pbColorPass, bool* pbAuxPass, bool* pbShadowPass, bool* pbSpecularPass) {
    if (m_pParent != 0) {
        if (m_nLastFrameId == m_pParent->m_nFrameId) {
            return false;
        }
        int nCategory = GetMeshCategory();
        if (!m_pParent->IsVisible() && !nCategory) {
            return false;
        }
    }

    if (m_pMaterial == 0) {
        *pbColorPass = true;
        *pbAuxPass = true;
        *pbSpecularPass = true;
        *pbShadowPass = (m_nShadowCaster != 0);
        return true;
    }

    *pbShadowPass = (m_nShadowCaster != 0);

    if (IsAlwaysLit() ||
        HasRenderFlag(0x800008) ||
        m_nDynamicOverride != 0 ||
        m_pMaterial->GetFlag0() ||
        m_pMaterial->GetFlag14() ||
        m_pMaterial->GetFlag6() ||
        m_pMaterial->GetFlag3()) {
        *pbColorPass = true;
        *pbAuxPass = true;
        *pbSpecularPass = true;
        return true;
    }

    if (HasRenderFlag(0x80000)) {
        bool bInRange = (m_fCameraDistance <= g_fMaxDetailDistance) && (m_fOpacity > 0.000001f);
        *pbSpecularPass = bInRange;
        *pbColorPass = bInRange;
        *pbAuxPass = bInRange || RequiresAuxPass();
        return true;
    }

    *pbColorPass = false;
    *pbSpecularPass = false;
    *pbAuxPass = RequiresAuxPass();
    return true;
}
