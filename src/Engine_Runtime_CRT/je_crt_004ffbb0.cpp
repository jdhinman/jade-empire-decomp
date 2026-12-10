// Function: je_crt_004ffbb0
// Address:  0x004ffbb0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:05:57.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffbb0
/*
 * Notes:
 * CModelLoader::LoadResourceInternal converts a CResRef to a lowercase null-terminated string and forwards it to the bound model node's LoadMeshByName virtual method.
 * 
 * Parameters: CResRef* pResRef (resource reference to load), int nParam (loading context/flags). Returns 1 if m_pModelNode is non-null and LoadMeshByName was invoked, or 0 if m_pModelNode is null.
 * 
 * Key fields: CModelLoader::m_pModelNode (+0x40, CAurModelNode* exposing LoadMeshByName at vtable offset +0x1C8).
 * 
 * Algorithm: Checks m_pModelNode; if null, immediately returns 0 after validating the /GS stack security cookie. Otherwise extracts the resource name into a 20-byte stack buffer szName via pResRef->GetResRefStr(szName), lowercases it in-place with CRT _strlwr(szName), calls m_pModelNode->LoadMeshByName(szName, nParam), and returns 1.
 * 
 * Compiler codegen details: The 20-byte local char array triggers MSVC 7.1 /GS cookie protection, creating a 0x18-byte stack frame with duplicated __security_check_cookie epilogues on the null-model early return and normal return paths.
 */

class CResRef {
public:
    void GetResRefStr(char* pOutBuf);
};

class CAurModelNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C();
    virtual void V190(); virtual void V194(); virtual void V198(); virtual void V19C();
    virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC();
    virtual void V1C0(); virtual void V1C4();
    virtual void LoadMeshByName(const char* szName, int nParam);
};

extern "C" char* _strlwr(char* pStr);

class CModelLoader {
public:
    int m_nPad0[16];
    CAurModelNode* m_pModelNode;

    int LoadResourceInternal(CResRef* pResRef, int nParam);
};

int CModelLoader::LoadResourceInternal(CResRef* pResRef, int nParam) {
    char szName[20];
    if (m_pModelNode == 0) {
        return 0;
    }
    pResRef->GetResRefStr(szName);
    _strlwr(szName);
    m_pModelNode->LoadMeshByName(szName, nParam);
    return 1;
}
