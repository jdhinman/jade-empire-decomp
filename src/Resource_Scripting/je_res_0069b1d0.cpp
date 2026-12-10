// Function: je_res_0069b1d0
// Address:  0x0069b1d0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:49:48.804Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069b1d0
/*
 * Notes:
 * CNWScriptDebugInfo::LoadNDB (VA 0x0069b1d0, Resource_Scripting.cpp) loads an NWScript debug symbol (.ndb) resource into the script debugger and validates its ASCII header signature ("NDB V1.0").
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWScriptDebugInfo instance; +0x08 CResNDB* m_pResNDB, +0x1C int32_t m_bLoaded.
 * - pFileName ([esp+4]): optional const CExoString* specifying the NDB resource name (null opens an empty CExoResRef, ret 0x4).
 * - CResNDB: vtable +0x04 Demand(), vtable +0x18 Release(); GetData() at 0x00664da0, GetSize() at 0x0065e600.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_bLoaded == 1.
 * 2. Constructs a local 16-byte CExoResRef from "" (0x00656c00) if pFileName is null or from *pFileName (0x00656be0) otherwise, and calls AttachResource(resRef, 0) (0x0069af40).
 * 3. Calls m_pResNDB->Demand(); returns 0 if unavailable.
 * 4. Fetches raw bytes via GetData() and queries GetSize(), then checks the magic bytes "NDB V" at offsets 0..4 and '.' at offset 6; on mismatch calls m_pResNDB->Release() and returns 0.
 * 5. Parses single-digit major (offset 5) and minor (offset 7) ASCII digits in '1'..'9' as major*10 + minor and verifies version == 10 ("V1.0"). On mismatch releases the resource and returns 0; on match sets m_bLoaded = 1 and returns 1.
 * 
 * Compiler Codegen Notes:
 * Declaring named CExoResRef locals in each branch causes MSVC 7.1 (/O2) to emit lea eax/ecx, [esp+0x8]; push reg instead of reusing the constructor return register, aligning the downstream register phase across all 90 instructions.
 */

#include "je_common.h"

struct CExoResRef {
    uint32_t m_aWords[4];

    CExoResRef(const char* szName);
    CExoResRef(const CExoString& sName);
};

class CResNDB {
public:
    virtual void V00();
    virtual int32_t Demand();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void Release();

    void* GetData();
    uint32_t GetSize();
};

class CNWScriptDebugInfo {
public:
    uint8_t m_pad00[0x8];
    CResNDB* m_pResNDB;
    uint8_t m_pad0C[0x10];
    int32_t m_bLoaded;

    void AttachResource(const CExoResRef& resRef, int32_t bFlag);
    int32_t LoadNDB(const CExoString* pFileName);
};

int32_t CNWScriptDebugInfo::LoadNDB(const CExoString* pFileName) {
    if (m_bLoaded == 1) {
        return 0;
    }

    if (!pFileName) {
        CExoResRef resEmpty("");
        AttachResource(resEmpty, 0);
    } else {
        CExoResRef resName(*pFileName);
        AttachResource(resName, 0);
    }

    if (!m_pResNDB->Demand()) {
        return 0;
    }

    char* pData = (char*)m_pResNDB->GetData();
    m_pResNDB->GetSize();

    if (pData[0] != 'N' || pData[1] != 'D' || pData[2] != 'B' ||
        pData[3] != ' ' || pData[4] != 'V' || pData[6] != '.') {
        m_pResNDB->Release();
        return 0;
    }

    int32_t nVersion = 0;
    if (pData[5] >= '1' && pData[5] <= '9') {
        nVersion = (pData[5] - '0') * 10;
    }
    if (pData[7] >= '1' && pData[7] <= '9') {
        nVersion += pData[7] - '0';
    }

    if (nVersion != 10) {
        m_pResNDB->Release();
        return 0;
    }

    m_bLoaded = 1;
    return 1;
}
