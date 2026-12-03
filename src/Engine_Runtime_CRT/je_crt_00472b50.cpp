// Function: je_crt_00472b50
// Address:  0x00472b50 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:37.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00472b50
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall getter (VA 0x00472B50, 154 bytes, ret 0xC) that retrieves a 28-byte (0x1C, 7-dword) value object by value from a container using two lookup parameters (key at [esp+0x40], index at [esp+0x44]) with fixed type discriminator 5 and flags 0. ABI and codegen rationale: because PropertyValue is 28 bytes and defines a non-trivial default constructor (je_crt_004784c0) and destructor while leaving copy construction and copy assignment trivial, MSVC .NET 2003 (/O2 /EHsc, pre-NRVO) passes a hidden sret return-buffer pointer as the first stack argument ([esp+0x3c], returned in eax) and establishes a C++ EH frame (fs:0x0) with a 0x20-byte local frame consisting of a 4-byte return-slot initialization flag ([esp+0xc]) and the 28-byte local object ([esp+0x10..0x2b]). After constructing the local object, the EH state advances to 1 before calling je_crt_00472810(this, key, index, 5, 0). Struct layout and edge cases: if the returned entry pointer is non-null, its value pointer at offset +0x08 is dereferenced and copied into the local object via 7-dword rep movsd; if the lookup returns null, the default-constructed local value is preserved unchanged. On exit, the local object is bitwise-copied into the caller's sret buffer via 7-dword rep movsd, the sret constructed flag is set to 1, the EH state drops to 0, and the local temporary is destroyed before restoring fs:0x0.
 */

#include "je_common.h"

struct PropertyValue {
    uint32_t data[7];
    PropertyValue();
    ~PropertyValue();
};

struct PropertyEntry {
    uint32_t header0;
    uint32_t header1;
    PropertyValue* value;
};

class PropertyContainer {
public:
    PropertyEntry* findEntry(uint32_t key, uint32_t index, uint32_t typeId, uint32_t flags);
    PropertyValue sub_00472b50(uint32_t key, uint32_t index);
};

PropertyValue PropertyContainer::sub_00472b50(uint32_t key, uint32_t index) {
    PropertyValue result;
    PropertyEntry* entry = findEntry(key, index, 5, 0);
    if (entry != 0) {
        result = *entry->value;
    }
    return result;
}
