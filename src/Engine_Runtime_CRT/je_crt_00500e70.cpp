// Function: je_crt_00500e70
// Address:  0x00500e70 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:37:13.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500e70
/*
 * Notes:
 * CModelLoader::LoadResource extracts a null-terminated lowercase string from a CResRef, notifies an optional resource observer, and delegates to LoadResourceInternal.
 * 
 * Parameters: CResRef* pResRef (16-character Aurora resource reference), int nParam (loader flags or context tag).
 * 
 * Key fields: CModelLoader::m_pNotifier (+0x90, optional CResourceNotifier* implementing NotifyResourceName at vtable offset +0x1C8).
 * 
 * Algorithm: Allocates a 20-byte local stack buffer szResName protected by a /GS stack security cookie. Extracts the resource name string via pResRef->GetResRefStr(szResName) and normalizes it to lowercase with CRT _strlwr(szResName). If m_pNotifier is non-null, invokes m_pNotifier->NotifyResourceName(szResName, nParam). Finally calls LoadResourceInternal(pResRef, nParam) and returns its status code after verifying the stack cookie.
 * 
 * Compiler codegen details: The 20-byte char array triggers MSVC 7.1 /GS buffer protection, producing a 0x18-byte stack frame (20 bytes for szResName plus 4 bytes for the security cookie checked via __security_check_cookie before ret 8).
 */

class CResRef {
public:
    void GetResRefStr(char* pOutBuf);
};

class CResourceNotifier {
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
    virtual void NotifyResourceName(const char* szName, int nParam);
};

extern "C" char* _strlwr(char* pStr);

class CModelLoader {
public:
    int m_nPad0[36];
    CResourceNotifier* m_pNotifier;

    int LoadResourceInternal(CResRef* pResRef, int nParam);
    int LoadResource(CResRef* pResRef, int nParam);
};

int CModelLoader::LoadResource(CResRef* pResRef, int nParam) {
    char szResName[20];
    pResRef->GetResRefStr(szResName);
    _strlwr(szResName);
    if (m_pNotifier != 0) {
        m_pNotifier->NotifyResourceName(szResName, nParam);
    }
    return LoadResourceInternal(pResRef, nParam);
}
