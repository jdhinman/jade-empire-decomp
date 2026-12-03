// Function: je_crt_00458570
// Address:  0x00458570 (1155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T18:43:53.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458570
/*
 * Notes:
 * Purpose: Initializes a runtime object from a reader handle (arg1) and two trailing context parameters (arg2, arg3), resolving metadata from two global table subsystems (indices 0x0c and 0x16) before finalizing an embedded sub-component at +0x0c and returning 1.
 * 
 * Struct offsets: On this (CMyObject): +0x0c embedded sub-component finalized with arg2 then arg3; +0x34 ID list populated by pReader->ReadIds(&m_idList, 0) with signed element count at +0x38; +0x60 int32 (default -1); +0x64 uint8 flag (default 0); +0x78 and +0x7c int32 fields (default 0); +0x80 and +0x84 int32 fields populated from subsystem 0x16. Subsystem array container holds count at +0x04 and void** table at +0x0c; assert container holds logger at +0x08 reporting line 0x72b (1835). Subsystem 0x0c contains a polymorphic table subobject at +0x1c whose vtable slot +0x0c fetches string columns (columns 4 and 1) and a direct method fetching an int row index from column 2.
 * 
 * ABI and codegen notes: MSVC .NET 2003 __thiscall (ret 0xc) with /EHsc SEH frame and 0x1c local frame (4-byte nRow at -0x28, 12-byte strVal at -0x24 with EH state 0, and a 12-byte overlaid slot at -0x18 for implicit const CStr12& temporaries assigned EH states 1 through 7). Copying m_idList.m_nCount into local int nCount reproduces mov eax,[esi+0x38]; cmp eax,1. Returning uint16_t via inline CRowId::GetId() prevents merging the 16-bit load into movzx [ebp], matching mov ax/di,[ebp+0] followed by movzx eax,reg16 and preserving ebp/edi register assignment. Implicit const char* conversion to const CStr12& avoids spilling the constructor return register, and MSVC reuses the dead arg1 stack slot for local int nTemp = 0.
 * 
 * Edge cases: If m_idList.m_nCount > 1, a fallback literal is set and all table lookups are skipped (ebp is shrink-wrapped inside the else branch). If column 4 is empty, a default literal is applied. If column 1 does not match the expected tag, all seven subsystem 0x16 lookups are skipped. Out-of-bounds subsystem index (count <= idx) triggers the assert handler before dereferencing the table.
 */

#include "je_common.h"

struct CStr12 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    CStr12();
    CStr12(const char* s);
    ~CStr12();
    int NotEquals(const char* s);
    int Equals(const char* s);
};

struct CRowId {
    uint16_t m_id;
    inline uint16_t GetId() const { return m_id; }
};

struct CAssertHandler {
    void Report(int line, const char* msg, int flags);
};

struct CSubsystemArray {
    uint32_t m_pad0;
    int32_t m_nCount;
    uint32_t m_pad8;
    void** m_pData;
};

struct CAppContainerA {
    CSubsystemArray* m_pSubsystems;
};

struct CAppContainerB {
    uint32_t m_pad0;
    uint32_t m_pad4;
    CAssertHandler* m_pAssert;
};

extern CAppContainerA* g_pAppA;
extern CAppContainerB* g_pAppB;

struct CTableBase {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetString(uint32_t row, int col, CStr12* out);
};

struct CSub12 {
    uint8_t m_pad[0x1c];
    CTableBase m_table;
    void GetInt(uint32_t row, int col, int* out);
};

struct CSub22 {
    void ReadA(int row, const CStr12& col, int32_t* out);
    void ReadB(int row, const CStr12& col, int32_t* out);
};

struct CIdList {
    uint32_t m_pad0;
    int32_t m_nCount;
    CRowId* GetFirst();
};

struct CGffReader {
    void ReadIds(CIdList* outList, int flags);
};

struct CSubComponent {
    void MethodA(void* arg);
    void MethodB(void* arg);
};

static inline void* GetSub(int idx) {
    CSubsystemArray* arr = g_pAppA->m_pSubsystems;
    if (arr->m_nCount <= idx) {
        g_pAppB->m_pAssert->Report(0x72b, "assert", 0);
    }
    return arr->m_pData[idx];
}

struct CMyObject {
    uint8_t m_pad00[0x0c];
    CSubComponent m_comp;
    uint8_t m_pad10[0x24];
    CIdList m_idList;
    uint8_t m_pad3c[0x24];
    int32_t m_nField60;
    uint8_t m_bField64;
    uint8_t m_pad65[0x13];
    int32_t m_nField78;
    int32_t m_nField7c;
    int32_t m_nField80;
    int32_t m_nField84;

    void SetStrPtr(CStr12* s);
    void SetStrLit(const char* s);
    int sub_00458570(CGffReader* pReader, void* pArg2, void* pArg3);
};

int CMyObject::sub_00458570(CGffReader* pReader, void* pArg2, void* pArg3) {
    m_bField64 = 0;
    m_nField60 = -1;
    m_nField78 = 0;
    m_nField7c = 0;
    pReader->ReadIds(&m_idList, 0);
    int nCount = m_idList.m_nCount;
    if (nCount > 1) {
        SetStrLit("err");
    } else {
        CStr12 strVal;
        CRowId* pId = m_idList.GetFirst();
        ((CSub12*)GetSub(0xc))->m_table.GetString(pId->GetId(), 4, &strVal);
        if (strVal.NotEquals("")) {
            SetStrPtr(&strVal);
        } else {
            SetStrLit("default");
        }
        ((CSub12*)GetSub(0xc))->m_table.GetString(pId->GetId(), 1, &strVal);
        if (strVal.Equals("match")) {
            int nRow;
            ((CSub12*)GetSub(0xc))->GetInt(pId->GetId(), 2, &nRow);
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c1", &m_nField78);
            ((CSub22*)GetSub(0x16))->ReadB(nRow, "c2", &m_nField80);
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c3", &m_nField84);
            int nTemp = 0;
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c4", &nTemp);
            m_bField64 = (uint8_t)nTemp;
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c5", &nTemp);
            m_nField60 = nTemp;
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c6", &nTemp);
            m_nField78 = nTemp;
            ((CSub22*)GetSub(0x16))->ReadA(nRow, "c7", &nTemp);
            m_nField7c = nTemp;
        }
    }
    m_comp.MethodA(pArg2);
    m_comp.MethodB(pArg3);
    return 1;
}
