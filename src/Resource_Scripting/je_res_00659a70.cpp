// Function: je_res_00659a70
// Address:  0x00659a70 (357 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:16:37.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659a70
/*
 * Notes:
 * C2DA::Load2DArray (.\exo2da.cpp / Resource_Scripting.cpp) demands the backing 2DA resource, parses its table data into memory, and manages the loaded state and resource lifetime.
 * 
 * Parameters and struct layout:
 * - __thiscall with no stack arguments (this in ECX); returns int (non-zero on success, 0 on failure).
 * - C2DA stores CRes* m_pRes at +0x08, CResRef m_cResRef (16 bytes) at +0x0C, and int m_bLoaded at +0x38.
 * - CRes exposes Demand() at vtable +0x04, Release() at vtable +0x18, and int m_bKeepLoaded at +0x38.
 * - Global g_pExoBase exposes CExoDebug* m_pDebug at +0x08 for Assert (line 0x583) and Warning (line 0x586) diagnostics.
 * 
 * Algorithm and side effects:
 * 1. Calls Unload2DArray() to clear any prior table state, then asserts that m_bLoaded is 0.
 * 2. Calls m_pRes->Demand(). On failure, builds a CExoString from m_cResRef.GetResRefStr(), logs "C2DA::Load2DArray: Failed to demand the 2DA " + sResRef via CExoDebug::Warning, and returns 0.
 * 3. Sets m_bLoaded = 1, queries m_pRes->GetData(), m_pRes->GetSize(), and m_pRes->m_bKeepLoaded, and invokes Load2DArrayData(pData, nSize, bKeepLoaded).
 * 4. If Load2DArrayData fails, or succeeds while m_bKeepLoaded is 0, resets m_bLoaded = 0 and calls m_pRes->Release(). Returns bSuccess.
 * 
 * Edge cases and codegen notes:
 * Under MSVC 7.1 /O2 /EHsc, the three 12-byte CExoString instances on the failure path allocate a 0x24-byte stack frame with SEH state transitions 0 -> 1 -> 2 -> 1 -> 0 -> -1. An inline CExoDebug::Warning(int, const char*, const CExoString&) wrapper loads g_pExoBase->m_pDebug into ESI right after operator+ and before CStr(), and the symmetric if/else Release branches trigger MSVC's inline epilogue tail-duplication with exact EBP/EDI coloring.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString(const char* sSource);
    ~CExoString();
    CExoString operator+(const CExoString& sOther) const;
    const char* CStr() const;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
    void Warning(int nLine, const char* sFile, const char* sMessage);
    void Warning(int nLine, const char* sFile, const CExoString& sMessage) {
        Warning(nLine, sFile, sMessage.CStr());
    }
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CRes {
public:
    virtual void VFunc00();
    virtual int Demand();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void Release();

    unsigned char m_pad04[0x34];
    int m_bKeepLoaded;

    void* GetData();
    int GetSize();
};

class CResRef {
public:
    char m_resRef[16];
    const char* GetResRefStr() const;
};

class C2DA {
public:
    unsigned char m_pad00[0x08];
    CRes* m_pRes;
    CResRef m_cResRef;
    unsigned char m_pad1C[0x1C];
    int m_bLoaded;

    void Unload2DArray();
    int Load2DArrayData(void* pData, int nSize, int bKeepLoaded);
    int Load2DArray();
};

int C2DA::Load2DArray() {
    Unload2DArray();

    if (m_bLoaded) {
        g_pExoBase->m_pDebug->Assert(0x583, ".\\exo2da.cpp", 0);
    }

    if (!m_pRes->Demand()) {
        CExoString sResRef(m_cResRef.GetResRefStr());
        g_pExoBase->m_pDebug->Warning(
            0x586,
            ".\\exo2da.cpp",
            CExoString("C2DA::Load2DArray: Failed to demand the 2DA ") + sResRef
        );
        return 0;
    }

    m_bLoaded = 1;
    void* pData = m_pRes->GetData();
    int nSize = m_pRes->GetSize();
    int bKeepLoaded = m_pRes->m_bKeepLoaded;
    int bSuccess = Load2DArrayData(pData, nSize, bKeepLoaded);

    if (bSuccess) {
        if (!bKeepLoaded) {
            m_bLoaded = 0;
            m_pRes->Release();
        }
    } else {
        m_bLoaded = 0;
        m_pRes->Release();
    }

    return bSuccess;
}
