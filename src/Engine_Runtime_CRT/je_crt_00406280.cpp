// Function: je_crt_00406280
// Address:  0x00406280 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:23.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406280
/*
 * Notes:
 * Purpose: Retrieves a localized/table string by reference ID (strRef) from a global table array indexed by tableIndex and returns the 12-byte string object by value. Control Flow & Edge Cases: If tableIndex == 3, it is remapped to 0 before bounds checking (MSVC 2003 jump-threads the remapped 0 directly past the tableIndex < 0 check to the upper-bound comparison against g_stringTableCount). If tableIndex < 0 or tableIndex >= g_stringTableCount, it invokes a non-fatal diagnostic/assert logger via g_debugContext->logger (at offset +0x08) with line number 0x72b (1835), source string literal, and flag 0, then continues execution into the table lookup without early return—meaning an out-of-bounds index will still dereference g_stringTables[tableIndex] unless the logger aborts. Struct Offsets & Virtual Dispatch: Each StringTableEntry* in g_stringTables embeds a polymorphic StringProvider subobject at offset +0x1c; GetString is invoked through vtable slot 3 (offset +0x0c) with arguments (strRef, 1, &result). ABI & Codegen Rationale: Compiled as a __thiscall member function returning a 12-byte non-POD object by value (3 stack args: hidden return pointer at [esp+0x24], strRef at [esp+0x28], tableIndex at [esp+0x2c]; ret 0xc; unused ecx). Under MSVC .NET 2003 /EHsc (which lacks NRVO), the 0x10-byte local frame holds the 4-byte return-constructed bitmask at [esp+0x4] and the 12-byte local result at [esp+0x8], transitioning EH state from -1 to 1 after default construction, copy-constructing the hidden return slot, setting the flag to 1 and state byte to 0, and destroying the local copy before returning the hidden pointer in eax.
 */

#include "je_common.h"

struct LocalizedString {
    char* m_data;
    uint32_t m_len;
    uint32_t m_flags;
    LocalizedString();
    LocalizedString(const LocalizedString& other);
    ~LocalizedString();
};

struct AssertLogger {
    void Report(int32_t line, const char* file, int32_t code);
};

struct DebugContext {
    uint32_t pad0;
    uint32_t pad4;
    AssertLogger* logger;
};

struct StringProvider {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void GetString(int32_t strRef, int32_t flag, LocalizedString* outStr);
};

struct StringTableEntry {
    uint8_t pad[0x1c];
    StringProvider provider;
};

extern DebugContext* g_debugContext;
extern StringTableEntry** g_stringTables;
extern int32_t g_stringTableCount;

struct StringTableManager {
    LocalizedString sub_00406280(int32_t strRef, int32_t tableIndex);
};

LocalizedString StringTableManager::sub_00406280(int32_t strRef, int32_t tableIndex) {
    LocalizedString result;
    if (tableIndex == 3) {
        tableIndex = 0;
    }
    if (tableIndex < 0 || tableIndex >= g_stringTableCount) {
        g_debugContext->logger->Report(0x72b, "StringTable.cpp", 0);
    }
    g_stringTables[tableIndex]->provider.GetString(strRef, 1, &result);
    return result;
}
