// Function: je_res_00662640
// Address:  0x00662640 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:22:56.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00662640
/*
 * Notes:
 * ### Overview
 * `sub_00662640` (`CResFile::Open`) initializes a heap-allocated stream wrapper (`m_p4C`, 4 bytes) and polymorphic `0x34`-byte stream implementation (`CStream34`, constructed by `sub_00661bc0`) for a resource/file reader object (called from `sub_00662f20`).
 * 
 * ### Execution Flow
 * 1. Checks a global initialization flag and logs code `0x25F` via `g_pLogger->Log` if unset.
 * 2. Marks `m_n48 = 1`, allocates `m_p4C = new CStreamHolder` (4 bytes), and returns `0` on allocation failure.
 * 3. Allocates `m_p4C->m_pStream = new CStream34()` (`0x34` bytes, EH `trylevel 0`); if allocation fails, frees `m_p4C`, nulls `m_p4C`, and returns `0`.
 * 4. Copies `this->m_s2C` (file/resource path string) into `m_pStream->m_sName` (`+0x04`) via `CString0C::operator=` (`sub_00653700`), sets `m_n0C = nArg2`, and increments `m_n08`.
 * 5. If `m_n04 != 0`, returns virtual `m_pStream->VFunc30(0)` (vtable `+0x30`); otherwise calls virtual `m_pStream->VFunc1C()` (vtable `+0x1C`) and returns `this->Func77(nArg1)` (`sub_00662450`).
 * 
 * ### Modding Notes
 * - `m_n04` selects between two open/read modes (virtual `+0x30` vs. virtual `+0x1C` followed by `sub_00662450`), while `nArg3` is ignored.
 */

#include "je_common.h"

struct CLogger {
    void Log(int32_t nCode, const char* sFile, const char* sMsg);
};

extern int32_t g_bFlag;
extern CLogger* g_pLogger;

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C& operator=(const CString0C& rhs);
};

class CStream34 {
public:
    CString0C m_sName;
    uint8_t m_pad10[0x24];

    CStream34();
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void VFunc1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual int32_t VFunc30(int32_t nArg);
};

struct CStreamHolder {
    CStream34* m_pStream;
};

class CResFile {
public:
    int32_t m_n00;
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
    uint8_t m_pad10[0x1c];
    CString0C m_s2C;
    uint8_t m_pad38[0x10];
    int32_t m_n48;
    CStreamHolder* m_p4C;

    int32_t Func77(int32_t nArg1);
    int32_t Open(int32_t nArg1, int32_t nArg2, int32_t nArg3);
};

int32_t CResFile::Open(int32_t nArg1, int32_t nArg2, int32_t nArg3) {
    if (!g_bFlag) {
        g_pLogger->Log(0x25f, "file.cpp", 0);
    }
    m_n48 = 1;
    m_p4C = new CStreamHolder;
    if (!m_p4C) {
        return 0;
    }
    m_p4C->m_pStream = new CStream34();
    if (!m_p4C->m_pStream) {
        delete m_p4C;
        m_p4C = 0;
        return 0;
    }
    m_p4C->m_pStream->m_sName = m_s2C;
    m_n0C = nArg2;
    m_n08++;
    if (m_n04 != 0) {
        return m_p4C->m_pStream->VFunc30(0);
    }
    m_p4C->m_pStream->VFunc1C();
    return Func77(nArg1);
}
