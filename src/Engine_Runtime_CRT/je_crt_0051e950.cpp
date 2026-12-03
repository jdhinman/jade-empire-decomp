// Function: je_crt_0051e950
// Address:  0x0051e950 (288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:18:47.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e950
/*
 * Notes:
 * GUI control loader that searches a GFF list (such as the CONTROLS list inside a .gui file) for an entry matching a given TAG string. It stores the parent/panel handle nArg1 at +0x28, queries the list length via CResGFF::GetListCount (0x00651030), and loops over each list element using CResGFF::GetListElement (0x00651090) and CResGFF::ReadFieldCExoString (0x00651E90) with field name TAG and an empty default string. When the element TAG matches szTag (0x00653860), it invokes the virtual control loader at vtable+0x38 passing (pGff, &resStruct) and breaks out of the loop. UI modders editing .gui GFF files can verify that control binding is driven strictly by the first matching TAG string in the list.
 */

typedef int int32_t;

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString();
    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int32_t operator==(const char* sz);
};

struct CResStruct {
    int32_t m_nId;
    CResStruct() : m_nId(-1) {}
    ~CResStruct() {}
};

struct CGffFile {
    int32_t GetListCount(void* pList);
    void GetListElement(CResStruct* pStruct, void* pList, int32_t nIdx);
    CExoString ReadCExoString(CResStruct* pStruct, const char* szField, int32_t* pSuccess, const CExoString& sDefault);
};

struct CPanel {
    char m_pad0[0x24];
    int32_t m_n28;

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void LoadControl(CGffFile* pGff, CResStruct* pStruct);

    void LoadFromGff(int32_t nArg1, CGffFile* pGff, void* pList, const char* szTag);
};

void CPanel::LoadFromGff(int32_t nArg1, CGffFile* pGff, void* pList, const char* szTag) {
    CResStruct resStruct;
    m_n28 = nArg1;
    int32_t nCount = pGff->GetListCount(pList);
    CExoString sTag;
    int32_t bSuccess;
    for (int32_t i = 0; i < nCount; i++) {
        pGff->GetListElement(&resStruct, pList, i);
        {
            CExoString sDef("");
            sTag = pGff->ReadCExoString(&resStruct, "TAG", &bSuccess, sDef);
        }
        if (sTag == szTag) {
            LoadControl(pGff, &resStruct);
            break;
        }
    }
}
