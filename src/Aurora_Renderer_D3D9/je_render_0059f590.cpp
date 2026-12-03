// Function: je_render_0059f590
// Address:  0x0059f590 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:51.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f590
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0059F590, 134 bytes, ret 0x14, 5 stack DWORDs) that configures a user clip/reflection plane on the D3D9 renderer object and optionally commits the state immediately. Parameters: Vector3 normal passed by value (esp+0x04..+0x0C), float dist (esp+0x10), and int32_t applyNow flag (esp+0x14). Struct layout on AuroraRendererD3D9 (this in ecx): vtable pointer at +0x00 with virtual commit method at vtable offset +0x230 (slot 140), 16-bit plane-active flag m_wClipPlaneActive at +0x12C, Vector3 m_vClipPlaneNormal at +0x130 (+0x130 x, +0x134 y, +0x138 z), and float m_fClipPlaneDist at +0x13C. Codegen rationale (MSVC .NET 2003 /O2 /Ob2): computing the squared normal length via an inlined two-reference dot-product helper VecDot(m_vClipPlaneNormal, m_vClipPlaneNormal) in z, y, x order causes the compiler to hoist lea eax,[ecx+0x130] before push esi and emit direct fld/fmul [eax+off] pairs without x87 CSE register preloading. Using `lenSq > 0.0f || dist != 0.0f` produces the exact `fcomp; fnstsw ax; test ah,0x41; je` followed by `fucompp; fnstsw ax; test ah,0x44; jp` sequence. Edge cases: a zero plane (normal=(0,0,0) and dist==0.0f) clears m_wClipPlaneActive to 0; NaN normal components fail the `> 0.0f` check and fall through to the `dist != 0.0f` test; when applyNow is non-zero, the virtual method at [vtable+0x230] is invoked with arguments (1, 0) regardless of whether the plane was activated or deactivated.
 */

#include "je_common.h"

inline float VecDot(const Vector3 &a, const Vector3 &b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

struct AuroraRendererD3D9 {
    virtual void VFunc000();
    virtual void VFunc001();
    virtual void VFunc002();
    virtual void VFunc003();
    virtual void VFunc004();
    virtual void VFunc005();
    virtual void VFunc006();
    virtual void VFunc007();
    virtual void VFunc008();
    virtual void VFunc009();
    virtual void VFunc010();
    virtual void VFunc011();
    virtual void VFunc012();
    virtual void VFunc013();
    virtual void VFunc014();
    virtual void VFunc015();
    virtual void VFunc016();
    virtual void VFunc017();
    virtual void VFunc018();
    virtual void VFunc019();
    virtual void VFunc020();
    virtual void VFunc021();
    virtual void VFunc022();
    virtual void VFunc023();
    virtual void VFunc024();
    virtual void VFunc025();
    virtual void VFunc026();
    virtual void VFunc027();
    virtual void VFunc028();
    virtual void VFunc029();
    virtual void VFunc030();
    virtual void VFunc031();
    virtual void VFunc032();
    virtual void VFunc033();
    virtual void VFunc034();
    virtual void VFunc035();
    virtual void VFunc036();
    virtual void VFunc037();
    virtual void VFunc038();
    virtual void VFunc039();
    virtual void VFunc040();
    virtual void VFunc041();
    virtual void VFunc042();
    virtual void VFunc043();
    virtual void VFunc044();
    virtual void VFunc045();
    virtual void VFunc046();
    virtual void VFunc047();
    virtual void VFunc048();
    virtual void VFunc049();
    virtual void VFunc050();
    virtual void VFunc051();
    virtual void VFunc052();
    virtual void VFunc053();
    virtual void VFunc054();
    virtual void VFunc055();
    virtual void VFunc056();
    virtual void VFunc057();
    virtual void VFunc058();
    virtual void VFunc059();
    virtual void VFunc060();
    virtual void VFunc061();
    virtual void VFunc062();
    virtual void VFunc063();
    virtual void VFunc064();
    virtual void VFunc065();
    virtual void VFunc066();
    virtual void VFunc067();
    virtual void VFunc068();
    virtual void VFunc069();
    virtual void VFunc070();
    virtual void VFunc071();
    virtual void VFunc072();
    virtual void VFunc073();
    virtual void VFunc074();
    virtual void VFunc075();
    virtual void VFunc076();
    virtual void VFunc077();
    virtual void VFunc078();
    virtual void VFunc079();
    virtual void VFunc080();
    virtual void VFunc081();
    virtual void VFunc082();
    virtual void VFunc083();
    virtual void VFunc084();
    virtual void VFunc085();
    virtual void VFunc086();
    virtual void VFunc087();
    virtual void VFunc088();
    virtual void VFunc089();
    virtual void VFunc090();
    virtual void VFunc091();
    virtual void VFunc092();
    virtual void VFunc093();
    virtual void VFunc094();
    virtual void VFunc095();
    virtual void VFunc096();
    virtual void VFunc097();
    virtual void VFunc098();
    virtual void VFunc099();
    virtual void VFunc100();
    virtual void VFunc101();
    virtual void VFunc102();
    virtual void VFunc103();
    virtual void VFunc104();
    virtual void VFunc105();
    virtual void VFunc106();
    virtual void VFunc107();
    virtual void VFunc108();
    virtual void VFunc109();
    virtual void VFunc110();
    virtual void VFunc111();
    virtual void VFunc112();
    virtual void VFunc113();
    virtual void VFunc114();
    virtual void VFunc115();
    virtual void VFunc116();
    virtual void VFunc117();
    virtual void VFunc118();
    virtual void VFunc119();
    virtual void VFunc120();
    virtual void VFunc121();
    virtual void VFunc122();
    virtual void VFunc123();
    virtual void VFunc124();
    virtual void VFunc125();
    virtual void VFunc126();
    virtual void VFunc127();
    virtual void VFunc128();
    virtual void VFunc129();
    virtual void VFunc130();
    virtual void VFunc131();
    virtual void VFunc132();
    virtual void VFunc133();
    virtual void VFunc134();
    virtual void VFunc135();
    virtual void VFunc136();
    virtual void VFunc137();
    virtual void VFunc138();
    virtual void VFunc139();
    virtual void ApplyClipPlane(int32_t enable, int32_t flags);

    uint8_t m_pad04[0x128];
    uint16_t m_wClipPlaneActive;
    uint16_t m_wPad12E;
    Vector3 m_vClipPlaneNormal;
    float m_fClipPlaneDist;

    void sub_0059f590(Vector3 normal, float dist, int32_t applyNow);
};

void AuroraRendererD3D9::sub_0059f590(Vector3 normal, float dist, int32_t applyNow) {
    m_vClipPlaneNormal = normal;
    m_fClipPlaneDist = dist;
    if (VecDot(m_vClipPlaneNormal, m_vClipPlaneNormal) > 0.0f || dist != 0.0f) {
        m_wClipPlaneActive = 1;
    } else {
        m_wClipPlaneActive = 0;
    }
    if (applyNow) {
        ApplyClipPlane(1, 0);
    }
}
