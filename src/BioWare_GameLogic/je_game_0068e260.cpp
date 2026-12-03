// Function: je_game_0068e260
// Address:  0x0068e260 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:27.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e260
/*
 * Notes:
 * Purpose: Performs a linear search over column 0 of an embedded 2DA/table interface to locate the first row whose string value matches the supplied query key, returning the 0-based row index or -1 if no match is found. Struct offsets and vtable layout: TableOwner contains a 28-byte header (0x00..0x1b) followed by an embedded polymorphic TableSubobject at offset +0x1c. TableSubobject exposes virtual GetRowCount() at vtable +0x08 (slot 2) and virtual GetCellString(int row, int col, TableString* outValue) at vtable +0x0c (slot 3). TableString is a 12-byte RAII string object constructed via je_crt_00653480, destroyed via je_render_005a1a50, and exposing CStr() at je_crt_00653f10; je_crt_006b56cc is a __cdecl two-argument C-string comparison returning 0 on equality. ABI and codegen rationale: Uses __stdcall with 2 stack parameters (ret 0x8) and standard MSVC 2003 /EHsc SEH unwinding (fs:0x0, try_level 0 during table traversal, -1 prior to ~TableString) over a 12-byte local frame (sub esp, 0xc). On match, the loop exits by assigning i = table->GetRowCount() rather than break, followed by the loop increment (add edi, 1 under /G7) and bound check; ebp is lazily spilled only when GetRowCount() > 0. Edge cases: Tables with GetRowCount() <= 0 return -1 without entering the loop or reading key; GetRowCount() is re-queried on every iteration and on match, and a single TableString buffer is reused across all rows.
 */

#include "je_common.h"

class TableString {
public:
    char* m_sString;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    TableString();
    ~TableString();
    const char* CStr() const;
};

class TableSubobject {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual int GetRowCount();
    virtual void GetCellString(int row, int col, TableString* outValue);
};

struct TableOwner {
    uint32_t m_header[7];
    TableSubobject m_table;
};

extern int __cdecl CompareStrings(const char* lhs, const char* rhs);

int __stdcall sub_0068e260(const TableString* key, TableOwner* owner) {
    int foundRow = -1;
    TableString cellValue;
    TableSubobject* table = &owner->m_table;
    for (int i = 0; i < table->GetRowCount(); ++i) {
        table->GetCellString(i, 0, &cellValue);
        if (CompareStrings(cellValue.CStr(), key->CStr()) == 0) {
            foundRow = i;
            i = table->GetRowCount();
        }
    }
    return foundRow;
}
