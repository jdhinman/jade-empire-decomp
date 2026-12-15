// Function: je_crt_0051a350
// Address:  0x0051a350 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:28:14.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a350
/*
 * Notes:
 * CGuiEffectBinding::ApplyStyleEntry (Engine_Runtime_CRT.cpp) applies a style entry's panel parameters, scaled duration, and localized label to a bound GUI effect object.
 * 
 * Parameters and struct layout:
 * - __thiscall taking one parameter: CGuiStyleEntry* pEntry (stack arg +0x04, ret 0x4).
 * - CGuiEffectBinding layout: CExoString m_sLabel (+0x18, 12 bytes), CGuiOwner* m_pOwner (+0x24), CGuiPanel* m_pPanel (+0x28), float m_fDuration (+0x2C).
 * - CGuiOwner exposes GetPrimaryTarget() at vtable +0x18 and GetSecondaryTarget() at vtable +0x3C.
 * - CGuiPrimaryTarget exposes GetScaleController() (+0xCC), GetPrimaryParam() (+0xE0), and GetSecondaryParam() (+0xE4). CGuiScaleController::GetChannel(0xFF) (+0x0C) returns a channel whose GetScaleMultiplier() (+0x50) returns a float on ST(0).
 * - CGuiPanel embeds CGuiSubController at +0x304; CGuiStyleEntry stores float m_fDuration at +0x08.
 * 
 * Algorithm and side effects:
 * 1. If m_pOwner->GetPrimaryTarget() is non-null, forwards its primary and secondary parameters to m_pPanel->SetPrimaryParam and m_pPanel->m_cSubController.SetSecondaryParam. Otherwise, if GetSecondaryTarget() is non-null, forwards m_pInner->m_nPrimaryParam (+0x1C -> +0x13C) to m_pPanel->SetPrimaryParam.
 * 2. Copies m_fDuration = pEntry->m_fDuration.
 * 3. If GetPrimaryTarget() is non-null, queries channel 0xFF's scale multiplier: if > 1.0f, scales m_fDuration by multiplier * 0.8f; otherwise scales m_fDuration by multiplier.
 * 4. Copies pEntry->GetLabel() into m_sLabel via a local CExoString.
 * 
 * Edge cases and codegen notes:
 * Handles missing primary/secondary targets cleanly without dereferencing null. Under MSVC 7.1 /O2 /EHsc, the local CExoString installs an SEH frame (0x0C local frame) and emits lea ecx, [esp+0x8]; push ecx for operator=, while caching pInner shifts the scratch register phase to match eax/ecx/edx allocation across the virtual calls.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CGuiScaleChannel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual float GetScaleMultiplier();
};

class CGuiScaleController {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CGuiScaleChannel* GetChannel(int nChannelId);
};

class CGuiPrimaryTarget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CGuiScaleController* GetScaleController();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual int GetPrimaryParam();
    virtual int GetSecondaryParam();
};

class CGuiSecondaryInner {
public:
    unsigned char m_pad00[0x13C];
    int m_nPrimaryParam;
};

class CGuiSecondaryTarget {
public:
    unsigned char m_pad00[0x1C];
    CGuiSecondaryInner* m_pInner;
};

class CGuiOwner {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGuiPrimaryTarget* GetPrimaryTarget();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CGuiSecondaryTarget* GetSecondaryTarget();
};

class CGuiSubController {
public:
    void SetSecondaryParam(int nValue);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x304];
    CGuiSubController m_cSubController;

    void SetPrimaryParam(int nValue);
};

class CGuiStyleEntry {
public:
    unsigned char m_pad00[0x08];
    float m_fDuration;

    CExoString GetLabel();
};

class CGuiEffectBinding {
public:
    unsigned char m_pad00[0x18];
    CExoString m_sLabel;
    CGuiOwner* m_pOwner;
    CGuiPanel* m_pPanel;
    float m_fDuration;

    void ApplyStyleEntry(CGuiStyleEntry* pEntry);
};

void CGuiEffectBinding::ApplyStyleEntry(CGuiStyleEntry* pEntry) {
    if (m_pOwner->GetPrimaryTarget()) {
        m_pPanel->SetPrimaryParam(m_pOwner->GetPrimaryTarget()->GetPrimaryParam());
        m_pPanel->m_cSubController.SetSecondaryParam(m_pOwner->GetPrimaryTarget()->GetSecondaryParam());
    } else if (m_pOwner->GetSecondaryTarget()) {
        CGuiSecondaryInner* pInner = m_pOwner->GetSecondaryTarget()->m_pInner;
        m_pPanel->SetPrimaryParam(pInner->m_nPrimaryParam);
    }

    m_fDuration = pEntry->m_fDuration;

    if (m_pOwner->GetPrimaryTarget()) {
        if (m_pOwner->GetPrimaryTarget()->GetScaleController()->GetChannel(0xFF)->GetScaleMultiplier() > 1.0f) {
            m_fDuration = m_pOwner->GetPrimaryTarget()->GetScaleController()->GetChannel(0xFF)->GetScaleMultiplier() * m_fDuration * 0.8f;
        } else {
            m_fDuration = m_pOwner->GetPrimaryTarget()->GetScaleController()->GetChannel(0xFF)->GetScaleMultiplier() * m_fDuration;
        }
    }

    CExoString sLabel = pEntry->GetLabel();
    m_sLabel = sLabel;
}
