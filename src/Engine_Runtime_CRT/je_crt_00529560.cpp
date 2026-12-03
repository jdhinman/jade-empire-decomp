// Function: je_crt_00529560
// Address:  0x00529560 (564 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:16.925Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529560
/*
 * Notes:
 * Purpose: CGuiControl::sub_00529560 loads a GUI control's embedded text configuration from a BioWare GFF child struct (named by sFieldName) via CResGFF::GetStructFromStruct and rebuilds the control's rendered text object. If the named sub-struct is absent, the method returns early without modifying the control.
 * 
 * Struct layout & offsets:
 * - CGuiControl+0x58: CRenderText* m_pRenderText (polymorphic text render object; vtable+0x00 is the virtual deleting destructor invoked by delete, vtable+0x08 is SetColor(const CColorVec&)).
 * - CGuiControl+0x5C: CGuiText m_text (aliased via ESI), laid out as:
 *   +0x00 (this+0x5C): 12-byte CTextString m_sText (with non-trivial destructor, CStr() helper)
 *   +0x10 (this+0x6C): 16-byte CTextResRef m_resFont (4x uint32_t backing; GetResRefStr extracts null-terminated font name)
 *   +0x20 (this+0x7C): 12-byte CColorVec m_vColor (RGB float triple, default 1.0f, 1.0f, 1.0f)
 *   +0x30 (this+0x8C): uint32_t bitfield where bit 6 (mask 0x40) stores m_bPulsing
 *   +0x34 (this+0x90): CGuiControl* m_pOwner back-pointer updated via SetOwner(this).
 * 
 * ABI & codegen rationale (MSVC .NET 2003 /O2 /GS /EHsc):
 * - __thiscall with 3 stack parameters (ret 0xC) and 0x54-byte local frame protected by /GS security cookie (triggered solely by char szFont[17] at -0x24; CTextResRef uses uint32_t[4] storage so /GS does not hoist defFont above the 12-byte ReadFieldCExoString return slot at -0x30).
 * - MSVC's stack slot packer reuses the dead sFieldName parameter slot (+0x0C) for the address-taken local int32_t bSuccess and reuses pResStruct (+0x08) to spill the vtable pointer inside inlined SetColor.
 * - Scoped default objects (defFont, defColor, defText) produce exact stack coloring (0x54 frame), lea+push addressing after constructors, and /EHsc unwind states (-1 -> 0 -> 1 -> 0 -> -1) around defText (-0x4C) and the temporary CTextString return (-0x30).
 * - Inline SetPulsing(int32_t) widens the uint8_t ReadFieldBYTE result into EAX before shifting to bit 6, matching register allocation through the rest of the epilogue.
 * 
 * Edge cases: Missing GFF child struct exits cleanly before allocating or freeing m_pRenderText; inlined SetColor guards both m_pOwner and m_pOwner->m_pRenderText against null before calling vtable+0x08; existing m_pRenderText is deleted and nulled before CreateRenderText assigns the replacement.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nStructIndex;
    CResStruct() : m_nStructIndex(-1) {}
};

struct CTextResRef {
    uint32_t m_resRef[4];
    CTextResRef(const char* szName);
    void GetResRefStr(char* szOut) const;
};

struct CColorVec {
    float x, y, z;
    CColorVec(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct CTextString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;
    CTextString(const char* szText);
    ~CTextString();
    const char* CStr() const;
};

struct CResGFF {
    int32_t GetStructFromStruct(CResStruct* pOut, CResStruct* pParent, const char* szLabel);
    CTextResRef ReadFieldCResRef(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, const CTextResRef& rDefault);
    CColorVec ReadFieldVECTOR(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, const CColorVec& rDefault);
    CTextString ReadFieldCExoString(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, const CTextString& rDefault);
    uint32_t ReadFieldDWORD(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, uint32_t nDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, int32_t nDefault);
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szLabel, int32_t& bSuccess, uint8_t nDefault);
};

struct CRenderText {
    virtual ~CRenderText();
    virtual void Reserved1();
    virtual void SetColor(const CColorVec& vColor);
};

extern CRenderText* __cdecl CreateRenderText(const char* szText, const char* szFont, const CColorVec& vColor);

struct CGuiControl;

struct CGuiText {
    CTextString m_sText;
    uint32_t m_nPad0C;
    CTextResRef m_resFont;
    CColorVec m_vColor;
    uint32_t m_nPad2C;
    uint32_t m_nFlagsPad : 6;
    uint32_t m_bPulsing : 1;
    uint32_t m_nFlagsRest : 25;
    CGuiControl* m_pOwner;

    void SetFont(const CTextResRef& resFont);
    void SetColor(const CColorVec& vColor);
    void SetText(const CTextString& sText);
    void SetStrRef(uint32_t nStrRef);
    void SetAlignment(int32_t nAlignment);
    void SetOwner(CGuiControl* pOwner);
    void SetPulsing(int32_t bPulsing) { m_bPulsing = bPulsing; }
};

struct CGuiControl {
    uint8_t m_pad00[0x58];
    CRenderText* m_pRenderText;
    CGuiText m_text;

    void sub_00529560(CResGFF* pResGFF, CResStruct* pResStruct, const CTextString& sFieldName);
};

inline void CGuiText::SetColor(const CColorVec& vColor) {
    m_vColor = vColor;
    if (m_pOwner != 0 && m_pOwner->m_pRenderText != 0) {
        m_pOwner->m_pRenderText->SetColor(m_vColor);
    }
}

void CGuiControl::sub_00529560(CResGFF* pResGFF, CResStruct* pResStruct, const CTextString& sFieldName) {
    CResStruct fieldStruct;
    if (pResGFF->GetStructFromStruct(&fieldStruct, pResStruct, sFieldName.CStr())) {
        int32_t bSuccess;
        {
            CTextResRef defFont("default");
            m_text.SetFont(pResGFF->ReadFieldCResRef(&fieldStruct, "FONT", bSuccess, defFont));
        }
        {
            CColorVec defColor(1.0f, 1.0f, 1.0f);
            m_text.SetColor(pResGFF->ReadFieldVECTOR(&fieldStruct, "COLOR", bSuccess, defColor));
        }
        {
            CTextString defText("");
            m_text.SetText(pResGFF->ReadFieldCExoString(&fieldStruct, "TEXT", bSuccess, defText));
        }
        m_text.SetStrRef(pResGFF->ReadFieldDWORD(&fieldStruct, "STRREF", bSuccess, 0xFFFFFFFF));
        m_text.SetAlignment(pResGFF->ReadFieldINT(&fieldStruct, "ALIGNMENT", bSuccess, 9));
        m_text.SetPulsing(pResGFF->ReadFieldBYTE(&fieldStruct, "PULSING", bSuccess, 0));
        if (m_pRenderText != 0) {
            delete m_pRenderText;
            m_pRenderText = 0;
        }
        char szFont[17];
        m_text.m_resFont.GetResRefStr(szFont);
        m_pRenderText = CreateRenderText(m_text.m_sText.CStr(), szFont, m_text.m_vColor);
        m_text.SetOwner(this);
    }
}
