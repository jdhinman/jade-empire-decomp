// Function: je_crt_00458a00
// Address:  0x00458a00 (1100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:44.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458a00
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall initializer/loader method (VA 0x00458A00, 1100 bytes, 311 instructions, 6 stack arguments, ret 0x18) on a 0x88-byte game configuration/resource object. Struct layout: +0x00..+0x0B embeds a 12-byte BioWare string (`m_sName`), +0x0C..+0x33 holds a sub-object receiving `arg3` and `arg4` at the end of initialization, +0x34..+0x5F holds a sub-object initialized via `Init(rowId, arg2, 0)`, +0x60 stores a 32-bit default/override integer, +0x64 stores an 8-bit flag byte, and +0x78..+0x84 store four 32-bit table-populated fields (`m_nField78`, `m_nField7C`, `m_nField80`, `m_nField84`). The function accesses two global engine subsystems via a bounds-checked registry array (`g_pSystemRegistry->m_pSystems`), logging an assertion at source line 0x72B (1835) through `g_pAssertSystem->m_pLogger` whenever `m_nCount <= index`. It first queries subsystem 0x0C (`TableSystem`) through its virtual reader interface at +0x1C (vtable slot +0x0C) for column 4 of `rowId`, assigning a fallback literal to `m_sName` if empty or copying the fetched string otherwise. It then reads column 1 of `rowId`; if it matches the expected type tag, it resolves a secondary row index from column 2 (`subRow`) and performs seven lookups against subsystem 0x16 (`ConfigSystem`) using scoped 12-byte string keys to populate `+0x78`, `+0x80`, `+0x84`, and via a zero-initialized `tempVal` to override `+0x64`, `+0x60`, `+0x78`, and `+0x7C`. ABI/codegen notes: Standard MSVC .NET 2003 `/EHsc` unwinding tracks `value` (state 0, `[esp+0x10]`) and the seven non-overlapping scoped key strings (states 1..7 sharing `[esp+0x1C]`, total 0x18-byte local frame). MSVC coalesces the address-taken locals `subRow` and `tempVal` into the dead stack parameter slots of `arg6` (`+0x1C`) and `arg5` (`+0x18`), and requires `m_nField64` to be assigned before `m_nField60` to match register scheduling. Edge cases: if column 1 does not match the tag, all seven subsystem 0x16 queries are skipped and the caller-supplied defaults in `+0x60`/`+0x64` remain intact; the method unconditionally finishes by updating the `+0x0C` sub-object and returning 1.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    AssertLogger *m_pLogger;
};

struct BioString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString();
    BioString(const char *str);
    ~BioString();
    BioString &operator=(const BioString &other);
    BioString &operator=(const char *str);
    int32_t operator==(const char *str) const;
};

struct SystemArray {
    uint32_t m_nPad00;
    int32_t m_nCount;
    uint32_t m_nCapacity;
    void **m_pItems;
};

struct SystemRegistry {
    SystemArray *m_pSystems;
};

extern SystemRegistry *g_pSystemRegistry;
extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct TableReaderInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void GetStringEntry(int32_t row, int32_t col, BioString *out);
};

struct TableSystem {
    uint8_t m_pad00[0x1c];
    TableReaderInterface m_reader;

    void GetIntEntry(int32_t row, int32_t col, int32_t *out);
};

struct ConfigSystem {
    void GetValueA(int32_t row, const BioString &col, int32_t *out);
    void GetValueB(int32_t row, const BioString &col, int32_t *out);
    void GetValueC(int32_t row, const BioString &col, int32_t *out);
};

struct SubObject0C {
    uint8_t m_pad[0x28];
    void SetFirst(int32_t val);
    void SetSecond(int32_t val);
};

struct SubObject34 {
    uint8_t m_pad[0x2c];
    void Init(int32_t a1, int32_t a2, int32_t a3);
};

inline void *GetSystemByIndex(int32_t index) {
    SystemArray *arr = g_pSystemRegistry->m_pSystems;
    if (arr->m_nCount <= index) {
        g_pAssertSystem->m_pLogger->Report(0x72b, g_szAssertFile, 0);
    }
    return arr->m_pItems[index];
}

struct TargetObject {
    BioString m_sName;       // 0x00 .. 0x0b
    SubObject0C m_sub0C;     // 0x0c .. 0x33
    SubObject34 m_sub34;     // 0x34 .. 0x5f
    int32_t m_nField60;      // 0x60
    uint8_t m_nField64;      // 0x64
    uint8_t m_pad65[0x13];   // 0x65 .. 0x77
    int32_t m_nField78;      // 0x78
    int32_t m_nField7C;      // 0x7c
    int32_t m_nField80;      // 0x80
    int32_t m_nField84;      // 0x84

    int32_t sub_00458a00(int32_t rowId, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);
};

int32_t TargetObject::sub_00458a00(int32_t rowId, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6) {
    BioString value;
    m_nField64 = (uint8_t)arg5;
    m_nField60 = arg6;
    m_sub34.Init(rowId, arg2, 0);

    ((TableSystem *)GetSystemByIndex(0xc))->m_reader.GetStringEntry(rowId, 4, &value);
    if (value == "") {
        m_sName = "default";
    } else {
        m_sName = value;
    }

    ((TableSystem *)GetSystemByIndex(0xc))->m_reader.GetStringEntry(rowId, 1, &value);
    if (value == "type") {
        int32_t subRow;
        ((TableSystem *)GetSystemByIndex(0xc))->GetIntEntry(rowId, 2, &subRow);

        {
            BioString colName("col1");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueA(subRow, colName, &m_nField78);
        }
        {
            BioString colName("col2");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueB(subRow, colName, &m_nField80);
        }
        {
            BioString colName("col3");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueA(subRow, colName, &m_nField84);
        }

        int32_t tempVal = 0;
        {
            BioString colName("col4");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueC(subRow, colName, &tempVal);
        }
        m_nField64 = (uint8_t)tempVal;

        {
            BioString colName("col5");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueC(subRow, colName, &tempVal);
        }
        m_nField60 = tempVal;

        {
            BioString colName("col6");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueC(subRow, colName, &tempVal);
        }
        m_nField78 = tempVal;

        {
            BioString colName("col7");
            ((ConfigSystem *)GetSystemByIndex(0x16))->GetValueC(subRow, colName, &tempVal);
        }
        m_nField7C = tempVal;
    }

    m_sub0C.SetFirst(arg3);
    m_sub0C.SetSecond(arg4);
    return 1;
}
