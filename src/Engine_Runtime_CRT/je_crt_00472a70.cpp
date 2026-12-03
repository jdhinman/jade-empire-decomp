// Function: je_crt_00472a70
// Address:  0x00472a70 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:49.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472a70
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall typed string lookup method (VA 0x00472A70, 148 bytes, ret 0xC) returning a 12-byte managed string object by value through the MSVC hidden return-UDT pointer passed as the first stack argument ([esp+0x24] after prologue). The method default-constructs a local 12-byte string (`je_crt_00653480`) at [esp+0x8] and calls `this->FindEntry(keyA, keyB, 3, 0)` (`je_crt_00472810`), where type code 3 selects a string entry and 0 disables creating a missing entry. If a non-null entry pointer is returned, it reads the string pointer at entry offset +0x08 (`[eax+0x8]`) and assigns it into the local string via `operator=` (`je_crt_00653700`). On both hit and miss paths (missing key yields an empty default-constructed string), it copy-constructs the caller's hidden return object (`je_crt_00653540`), sets the compiler-generated return-UDT guard flag at [esp+0x4] to 1, transitions the /EHsc unwind state from 1 to 0 (byte store at [esp+0x1c]), destroys the local temporary (`je_render_005a1a50`), restores the SEH chain from [esp+0x14], and returns the hidden return object address in eax.
 */

#include "je_common.h"

struct StringValue {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;

    StringValue();
    StringValue(const StringValue &other);
    ~StringValue();
    StringValue &operator=(const char *text);
};

struct ConfigEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    const char *m_szValue;
};

struct ConfigTable {
    ConfigEntry *FindEntry(uint32_t keyA, uint32_t keyB, int32_t valueType, int32_t createIfMissing);
    StringValue sub_00472a70(uint32_t keyA, uint32_t keyB);
};

StringValue ConfigTable::sub_00472a70(uint32_t keyA, uint32_t keyB) {
    StringValue result;
    ConfigEntry *entry = FindEntry(keyA, keyB, 3, 0);
    if (entry != 0) {
        result = entry->m_szValue;
    }
    return result;
}
