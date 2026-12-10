// Function: je_crt_00500c60
// Address:  0x00500c60 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:01:26.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500c60
/*
 * Notes:
 * CModelResource::CommitResource notifies the attached model loader of the resource's ResRef name (or an empty string if none is bound) and invokes FinalizeLoad to complete loading.
 * 
 * Parameters: None (__thiscall, returns int status code with ret 0).
 * 
 * Key fields: CModelResource::m_cResRef (+0x7C, 16-byte CResRef providing GetResRefStr(char*)), m_bHasResRef (+0x8C, non-zero when a valid ResRef is present), and m_pLoader (+0x90, CModelLoader* exposing virtual hook OnResourceName(const char*) at vtable offset +0x88).
 * 
 * Algorithm: Checks m_pLoader; if null, immediately returns 0. Otherwise checks m_bHasResRef: if non-zero, extracts the null-terminated string into a 17-byte stack buffer szResRef via m_cResRef.GetResRefStr(szResRef) and passes it to m_pLoader->OnResourceName(szResRef); otherwise passes the empty string literal "" (0x6E1635). Finally calls this->FinalizeLoad() and returns its result.
 * 
 * Compiler codegen details: Because szResRef[16] is a local character buffer, MSVC 7.1 under /GS allocates a 0x18-byte frame with the stack security cookie at [esp+0x14] and emits __security_check_cookie calls on both return paths.
 */

class CResRef {
public:
    char m_szData[16];
    void GetResRefStr(char* pOutStr);
};

class CModelLoader {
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
    virtual void OnResourceName(const char* pName);
};

class CModelResource {
public:
    int m_nPad0[31];
    CResRef m_cResRef;
    int m_bHasResRef;
    CModelLoader* m_pLoader;

    int FinalizeLoad();
    int CommitResource();
};

int CModelResource::CommitResource() {
    if (!m_pLoader) {
        return 0;
    }
    if (m_bHasResRef) {
        char szResRef[17];
        m_cResRef.GetResRefStr(szResRef);
        m_pLoader->OnResourceName(szResRef);
    } else {
        m_pLoader->OnResourceName("");
    }
    return FinalizeLoad();
}
