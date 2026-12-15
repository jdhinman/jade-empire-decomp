// Function: je_crt_00520a50
// Address:  0x00520a50 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:40:48.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520a50
/*
 * Notes:
 * CGuiCheckBox::Load deserializes a toggleable GUI checkbox/radio control from a GFF resource structure in the Aurora/Odyssey GUI subsystem.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `CGuiCheckBox*` deriving from `CGuiButton`, base size `0x2c8`):
 *   - `+0x2c8`: 1-bit `uint32_t m_bSelected : 1` bitfield storing the initial selected state.
 *   - `+0x2cc`: embedded `CGuiBorder m_SelectedBorder` (`0xc4` bytes) rendered when selected.
 *   - `+0x390`: embedded `CGuiBorder m_HilightSelectedBorder` rendered when highlighted and selected.
 * - `pGFF` (`CResGFF*`, `[esp+0x38]`): active GFF reader; `pStruct` (`CResStruct*`, `[esp+0x3c]`): control struct.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs scoped `CExoString("SELECTED")` (EH state 0) and invokes `m_SelectedBorder.Load` via vtable `+0x10`.
 * 2. Constructs scoped `CExoString("HILIGHTSELECTED")` (EH state 1) and invokes `m_HilightSelectedBorder.Load` via vtable `+0x10`.
 * 3. Reads `"ISSELECTED"` via `CResGFF::ReadFieldBYTE(pStruct, "ISSELECTED", &bSuccess, 0)` (default 0) and writes bit 0 to `m_bSelected`.
 * 4. Calls `CGuiButton::Load(pGFF, pStruct)` to load base `"BORDER"` and `"HILIGHT"` states.
 * 
 * Codegen: Assigning the `uint8_t` return of `ReadFieldBYTE` directly to `uint32_t : 1` makes MSVC 7.1 emit `xor eax,[esi+0x2c8]; and eax,1; xor [esi+0x2c8],eax` interleaved after `push edi; push ebx; mov ecx,esi`.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;
    CExoString(const char* pszString);
    ~CExoString();
};

class CResStruct;

class CResGFF {
public:
    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szFieldName, int32_t* pSuccess, uint8_t nDefault);
};

class CGuiBorder {
public:
    virtual void Destructor();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void Load(CResGFF* pGFF, CResStruct* pStruct, const CExoString& sTag);
};

class CGuiButton {
public:
    uint8_t m_pad00[0x2c8];
    void Load(CResGFF* pGFF, CResStruct* pStruct);
};

class CGuiCheckBox : public CGuiButton {
public:
    uint32_t m_bSelected : 1;
    CGuiBorder m_SelectedBorder;
    uint8_t m_pad2D0[0xc0];
    CGuiBorder m_HilightSelectedBorder;

    void Load(CResGFF* pGFF, CResStruct* pStruct);
};

void CGuiCheckBox::Load(CResGFF* pGFF, CResStruct* pStruct) {
    {
        CExoString sSelected("SELECTED");
        m_SelectedBorder.Load(pGFF, pStruct, sSelected);
    }
    {
        CExoString sHilightSelected("HILIGHTSELECTED");
        m_HilightSelectedBorder.Load(pGFF, pStruct, sHilightSelected);
    }
    int32_t bSuccess;
    m_bSelected = pGFF->ReadFieldBYTE(pStruct, "ISSELECTED", &bSuccess, 0);
    CGuiButton::Load(pGFF, pStruct);
}
