// Function: je_ui_005290a0
// Address:  0x005290a0 (294 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:11:49.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005290a0
/*
 * Notes:
 * CGuiImageWidget::LoadImageFromGff (0x005290A0, 294 bytes, UI_GUI_Menus.cpp) loads a GUI widget's image properties from a named child GFF struct, configuring texture resource, draw style, flip mode, rotation angle, and alignment bitfields.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiImageWidget*, ecx -> ebx): GUI widget containing an embedded CGuiImage at +0x6C (esi).
 * - pGff (CResGFF*, [esp+4] -> edi): GFF reader providing GetStructFromStruct (0x00651960), ReadFieldCResRef (0x00651DB0), ReadFieldINT (0x00651BF0), and ReadFieldFLOAT (0x00651C70).
 * - pParentStruct (CResStruct*, [esp+8]): parent GFF struct node.
 * - pFieldName (CExoString*, [esp+0xC]): child struct name queried via CStr() (0x00653F10).
 * - CGuiImage (+0x6C): +0x10 m_fRotate (float, at widget +0x7C), +0x24 bitfield word (bit 1 m_nDrawStyle, bits 2..5 m_nFlipStyle, bits 6..11 m_nAlignment), +0x28 m_pGeom (CGuiRenderGeom* notified via vtable +0x04 with &m_pGeom->m_nData), SetTexture at 0x00513D10.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a local CResStruct with m_nStructId = -1 and looks up the child struct named pFieldName->CStr() inside pParentStruct.
 * 2. If found, reads "IMAGE" (CResRef, default "") and calls m_image.SetTexture, then reads "DRAWSTYLE" (default 0) via SetDrawStyle, "FLIPSTYLE" (default 0) directly into the bitfield, "ROTATE" (float, default 0.0f) into m_fRotate, and "ALIGNMENT" (default 0x12) via SetAlignment.
 * 3. Both SetDrawStyle and SetAlignment mark m_pGeom dirty via virtual MarkDirty(&m_pGeom->m_nData) when m_pGeom is non-null.
 * 
 * Codegen Details:
 * - MSVC 7.1 allocates a 0x24-byte frame holding CResStruct (4 B) plus two 16-byte CResRef temporaries (default "" and sret return value), and reuses the dead pFieldName parameter slot for the address-taken bSuccess output flag.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CResRef {
public:
    uint32_t m_aData[4];

    CResRef(const char* szName);
};

class CExoString {
public:
    const char* CStr() const;
};

struct CResStruct {
    int32_t m_nStructId;

    CResStruct() : m_nStructId(-1) {}
};

class CResGFF {
public:
    int32_t GetStructFromStruct(CResStruct* pChild, CResStruct* pParent, const char* szLabel);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* szLabel, int32_t* pSuccess, const CResRef& rDefault);
    int32_t ReadFieldINT(CResStruct* pStruct, const char* szLabel, int32_t* pSuccess, int32_t nDefault);
    float ReadFieldFLOAT(CResStruct* pStruct, const char* szLabel, int32_t* pSuccess, float fDefault);
};

class CGuiRenderGeom {
public:
    virtual void VFunc00();
    virtual void MarkDirty(void* pData);

    int32_t m_nData;
};

class CGuiImage {
public:
    unsigned char m_pad00[0x10];
    float m_fRotate;
    unsigned char m_pad14[0x10];
    uint32_t m_bUnused0 : 1;
    uint32_t m_nDrawStyle : 1;
    uint32_t m_nFlipStyle : 4;
    uint32_t m_nAlignment : 6;
    CGuiRenderGeom* m_pGeom;

    void SetTexture(const CResRef& rResRef);

    void SetFlipStyle(uint32_t nFlip) {
        m_nFlipStyle = nFlip;
    }

    void SetDrawStyle(uint32_t nStyle) {
        m_nDrawStyle = nStyle;
        if (m_pGeom) {
            m_pGeom->MarkDirty(&m_pGeom->m_nData);
        }
    }

    void SetAlignment(uint32_t nAlign) {
        m_nAlignment = nAlign;
        if (m_pGeom) {
            m_pGeom->MarkDirty(&m_pGeom->m_nData);
        }
    }
};

class CGuiImageWidget {
public:
    unsigned char m_pad00[0x6C];
    CGuiImage m_image;

    void LoadImageFromGff(CResGFF* pGff, CResStruct* pParentStruct, CExoString* pFieldName);
};

void CGuiImageWidget::LoadImageFromGff(CResGFF* pGff, CResStruct* pParentStruct, CExoString* pFieldName) {
    CResStruct sChild;
    if (pGff->GetStructFromStruct(&sChild, pParentStruct, pFieldName->CStr())) {
        int32_t bSuccess;
        CResRef sDefault("");
        m_image.SetTexture(pGff->ReadFieldCResRef(&sChild, "IMAGE", &bSuccess, sDefault));
        m_image.SetDrawStyle(pGff->ReadFieldINT(&sChild, "DRAWSTYLE", &bSuccess, 0));
        m_image.SetFlipStyle(pGff->ReadFieldINT(&sChild, "FLIPSTYLE", &bSuccess, 0));
        m_image.m_fRotate = pGff->ReadFieldFLOAT(&sChild, "ROTATE", &bSuccess, 0.0f);
        m_image.SetAlignment(pGff->ReadFieldINT(&sChild, "ALIGNMENT", &bSuccess, 0x12));
    }
}
