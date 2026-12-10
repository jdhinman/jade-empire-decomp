// Function: je_res_00658c50
// Address:  0x00658c50 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:08:33.654Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658c50
/*
 * Notes:
 * C2DA::Unload2DArray (0x00658C50, located in .\exo2da.cpp) releases all dynamically allocated string or binary table buffers owned by a 2DA table, resets metadata strings and dimensions, and cancels any active CRes resource request.
 * 
 * Parameters (thiscall):
 * - this (ECX): C2DA* two-dimensional array table instance.
 * 
 * Key Structure Offsets:
 * - C2DA + 0x08: CRes* m_pRes (vtable +0x18 = CancelRequest()).
 * - C2DA + 0x0C: CExoResRef m_cResRef (16 bytes; cleared via 0x00655210).
 * - C2DA + 0x20, +0x64, +0x70: three 12-byte CExoString members (`m_sDefaultValue`, `m_sField64`, `m_sField70`), assigned `""` via 0x006537B0.
 * - C2DA + 0x2C, +0x30: int32_t m_nNumRows, m_nNumColumns.
 * - C2DA + 0x34, +0x38: int32_t m_bInitialized, m_bResLoaded.
 * - C2DA + 0x44: CExoString* m_pArrayData (text-mode 2DA cell array; freed with `delete[]`, emitting `__ehvec_dtor` + `operator delete[](p - 4)`).
 * - C2DA + 0x48, +0x4C: int32_t m_bBinaryMode, m_bSingleBuffer.
 * - C2DA + 0x50, +0x54, +0x60: char* m_pColData, m_pRowData, m_pRawBuffer.
 * - C2DA + 0x7C: int32_t m_nField7C (reset to -1).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bInitialized`: in text mode (`!m_bBinaryMode`), calls `delete[] m_pArrayData` and clears `+0x44, +0x3C, +0x40`; in binary mode, either frees `m_pRawBuffer` (single-buffer mode) or asserts at `.\exo2da.cpp` line 0x91 if `m_pRawBuffer` is non-null and frees `m_pColData` and `m_pRowData`, then zeroes `+0x50..+0x5C`.
 * 2. Resets `m_bInitialized`, `m_nNumRows`, `m_nNumColumns`, `m_bBinaryMode`, `m_bSingleBuffer` to 0, clears the three strings to `""`, and sets `m_nField7C = -1`.
 * 3. If `m_bResLoaded`, calls `m_pRes->CancelRequest()`, clears `m_bResLoaded = 0`, and resets `m_cResRef` to `""`.
 * 
 * Compiler Codegen Notes:
 * Using a 12-byte string class with a non-trivial destructor triggers `__ehvec_dtor` for `delete[] m_pArrayData` without introducing an SEH frame (no stack instances), while representing the 16-byte `CExoResRef` without a `char[16]` member suppresses `/GS` stack cookie insertion.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class C2DAString {
public:
    uint8_t m_pad00[0x0C];

    ~C2DAString();
    C2DAString& operator=(const char* szText);
};

struct CExoResRef {
    uint32_t m_nPart0;
    uint32_t m_nPart1;
    uint32_t m_nPart2;
    uint32_t m_nPart3;

    void SetResRef(CExoResRef* pOutTemp, const char* szText);
};

class CRes {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void CancelRequest();
};

class C2DA {
public:
    uint8_t m_pad00[0x08];
    CRes* m_pRes;
    CExoResRef m_cResRef;
    uint8_t m_pad1C[0x04];
    C2DAString m_sDefaultValue;
    int32_t m_nNumRows;
    int32_t m_nNumColumns;
    int32_t m_bInitialized;
    int32_t m_bResLoaded;
    int32_t m_nField3C;
    int32_t m_nField40;
    C2DAString* m_pArrayData;
    int32_t m_bBinaryMode;
    int32_t m_bSingleBuffer;
    char* m_pColData;
    char* m_pRowData;
    uint32_t m_nField58;
    uint32_t m_nField5C;
    char* m_pRawBuffer;
    C2DAString m_sField64;
    C2DAString m_sField70;
    int32_t m_nField7C;

    void Unload2DArray();
};

void C2DA::Unload2DArray() {
    if (m_bInitialized) {
        if (!m_bBinaryMode) {
            if (m_pArrayData) {
                delete[] m_pArrayData;
            }
            m_pArrayData = 0;
            m_nField3C = 0;
            m_nField40 = 0;
        } else {
            if (m_bSingleBuffer) {
                delete[] m_pRawBuffer;
                m_pRawBuffer = 0;
            } else {
                if (m_pRawBuffer) {
                    g_pExoBase->m_pDebug->Assert(0x91, ".\\exo2da.cpp", 0);
                }
                delete[] m_pColData;
                delete[] m_pRowData;
            }
            m_pColData = 0;
            m_pRowData = 0;
            m_nField58 = 0;
            m_nField5C = 0;
        }
    }

    m_bInitialized = 0;
    m_sDefaultValue = "";
    m_nNumRows = 0;
    m_nNumColumns = 0;
    m_bBinaryMode = 0;
    m_bSingleBuffer = 0;
    m_sField64 = "";
    m_sField70 = "";
    m_nField7C = -1;

    if (m_bResLoaded) {
        m_pRes->CancelRequest();
        CExoResRef sEmpty;
        m_bResLoaded = 0;
        m_cResRef.SetResRef(&sEmpty, "");
    }
}
