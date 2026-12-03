// Function: je_render_005a9ac0
// Address:  0x005a9ac0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:53.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a9ac0
/*
 * Notes:
 * Purpose: AuroraRendererD3D9::sub_005a9ac0 updates a two-level multiplicative float scale stored on the D3D9 renderer and propagates the resulting effective value to all registered dependent/child render objects. When bSetBase is true, the method rescales the effective value from the old base to the new base (m_fCurrentScale /= m_fBaseScale; m_fBaseScale = fValue; m_fCurrentScale *= fValue), preserving the relative multiplier while replacing the base scale. When bSetBase is false, it treats fValue as a new relative multiplier and sets m_fCurrentScale = fValue * m_fBaseScale. Struct Offsets (AuroraRendererD3D9): +0x44 (void* m_pD3DDevice, non-null guard pointer; returns false immediately if null), +0x238 (float m_fCurrentScale, effective scaled value), +0x23C (float m_fBaseScale, base/reference scale factor), +0x240 (CAuroraRenderChild** m_ppChildren, contiguous array of child object pointers), +0x244 (int32_t m_nChildCount, signed count of entries in m_ppChildren). Child interface: virtual method at vtable offset +0x148 (slot index 82) with __thiscall signature (float fValue, bool bSetBase), invoked with (m_fCurrentScale, false). ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function taking (float, bool) with callee stack cleanup (ret 0x8) and returning bool in AL. Under /O2 /Ob2 /Oi /Oy, MSVC interleaves the 32-bit integer copy m_fBaseScale = fValue (mov eax, [esp+8]; mov [esi+0x23c], eax) between x87 fdiv and fstp to hide divide latency, tail-merges the final store fstp DWORD PTR [esi+0x238] across both if/else paths, delays push edi / pop edi until the loop block, emits a 16-byte loop alignment nop (lea esp, [esp+0x0]), and passes m_fCurrentScale as a raw 32-bit dword (mov eax, [esi+0x238]; push eax) with push 0x0 for false. Edge Cases: Returns false without modifying state if m_pD3DDevice is null. When bSetBase is true, dividing by a zero m_fBaseScale will produce x87 infinity or NaN, which is then propagated to children. If m_nChildCount <= 0, the signed jle guard skips the virtual-call loop cleanly and returns true.
 */

#include "je_common.h"

class CAuroraRenderChild {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0;
    virtual bool ApplyScale(float fValue, bool bSetBase) = 0;
};

class AuroraRendererD3D9 {
public:
    uint8_t m_pad00[0x44];
    void* m_pD3DDevice;
    uint8_t m_pad48[0x1F0];
    float m_fCurrentScale;
    float m_fBaseScale;
    CAuroraRenderChild** m_ppChildren;
    int32_t m_nChildCount;

    bool sub_005a9ac0(float fValue, bool bSetBase);
};

bool AuroraRendererD3D9::sub_005a9ac0(float fValue, bool bSetBase) {
    if (m_pD3DDevice == 0) {
        return false;
    }
    if (bSetBase) {
        m_fCurrentScale /= m_fBaseScale;
        m_fBaseScale = fValue;
        m_fCurrentScale *= fValue;
    } else {
        m_fCurrentScale = fValue * m_fBaseScale;
    }
    for (int32_t i = 0; i < m_nChildCount; ++i) {
        m_ppChildren[i]->ApplyScale(m_fCurrentScale, false);
    }
    return true;
}
