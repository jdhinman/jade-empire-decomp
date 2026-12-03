// Function: je_ui_005250a0
// Address:  0x005250a0 (564 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:31:32.233Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005250a0
/*
 * Notes:
 * CGuiListBox::LoadProtoItem (VA 0x005250a0, UI_GUI_Menus.cpp) deserializes the prototype item widget for a list box from a GFF struct (PROTOITEM), instantiating the appropriate GUI control subclass and loading its properties.
 * 
 * GFF lookup: initializes a local CResStruct (-1) and calls pGFF->GetStructFromStruct(&protoStruct, pStruct, "PROTOITEM"), returning immediately if absent. Reads CONTROLTYPE via ReadFieldINT and stores the 4-bit type into the bitfield at +0x514 bits 11..14 (mask 0x7800).
 * 
 * Factory switch: dispatches on m_nProtoType (range 0..8 via jump table) to allocate one of five GUI control types under SEH protection (states 0..4): CGuiLabel (0x1f0 bytes), CGuiProto2B4 (0x2b4 bytes), CGuiButton (0x2c4 bytes), CGuiProto454 (0x454 bytes), or CGuiProto2DC (0x2dc bytes), storing the result in m_pProtoItem at +0x524. Unrecognized control types log an assertion failure at line 0x11ea through g_pErrorSystem->m_pLogger.
 * 
 * Initialization: if m_pProtoItem is non-null, calls m_pProtoItem->LoadFromGFF(this, pGFF, pStruct, "PROTOITEM") with an implicit CExoString temporary (SEH state 5). Modders designing custom GUI list boxes in .gui GFF files can choose among these five supported PROTOITEM control types.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    ~CExoString();
};

class CResStruct {
public:
    int32_t m_nStructId;
    CResStruct() { m_nStructId = -1; }
};

class CResGFF {
public:
    int32_t GetStructFromStruct(CResStruct* pOut, CResStruct* pParent, const char* szField);
    uint32_t ReadFieldINT(CResStruct* pStruct, const char* szField, int32_t* pSuccess, uint32_t nDefault);
};

class CAssertLogger {
public:
    void Log(int32_t nLine, const char* szFile, const char* szMsg);
};

class CErrorSystem {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CAssertLogger* m_pLogger;
};

extern CErrorSystem* g_pErrorSystem;

class CGuiControl {
public:
    void LoadFromGFF(void* pParent, CResGFF* pGFF, CResStruct* pStruct, const CExoString& sField);
};

class CGuiLabel : public CGuiControl {
public:
    uint8_t m_data[0x1f0];
    CGuiLabel();
};

class CGuiProto2B4 : public CGuiControl {
public:
    uint8_t m_data[0x2b4];
    CGuiProto2B4();
};

class CGuiButton : public CGuiControl {
public:
    uint8_t m_data[0x2c4];
    CGuiButton();
};

class CGuiProto454 : public CGuiControl {
public:
    uint8_t m_data[0x454];
    CGuiProto454();
};

class CGuiProto2DC : public CGuiControl {
public:
    uint8_t m_data[0x2dc];
    CGuiProto2DC();
};

class CGuiListBox {
public:
    uint8_t m_pad000[0x514];
    uint32_t m_nBitPad : 11;
    uint32_t m_nProtoType : 4;
    uint8_t m_pad518[0x0c];
    CGuiControl* m_pProtoItem;  // 0x524

    void LoadProtoItem(CResGFF* pGFF, CResStruct* pStruct);
};

void CGuiListBox::LoadProtoItem(CResGFF* pGFF, CResStruct* pStruct) {
    CResStruct protoStruct;
    if (!pGFF->GetStructFromStruct(&protoStruct, pStruct, "PROTOITEM")) {
        return;
    }

    int32_t bSuccess;
    m_nProtoType = pGFF->ReadFieldINT(&protoStruct, "CONTROLTYPE", &bSuccess, 0);

    switch (m_nProtoType) {
    case 0:
        m_pProtoItem = new CGuiLabel();
        break;
    case 1:
        m_pProtoItem = new CGuiProto2B4();
        break;
    case 2:
        m_pProtoItem = new CGuiButton();
        break;
    case 3:
        m_pProtoItem = new CGuiProto454();
        break;
    case 8:
        m_pProtoItem = new CGuiProto2DC();
        break;
    default:
        g_pErrorSystem->m_pLogger->Log(0x11ea, "UI_GUI_Menus.cpp", "Unknown proto control type");
        break;
    }

    if (m_pProtoItem != 0) {
        m_pProtoItem->LoadFromGFF(this, pGFF, pStruct, "PROTOITEM");
    }
}
