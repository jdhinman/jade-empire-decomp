// Function: je_crt_004bec00
// Address:  0x004bec00 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:39.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bec00
/*
 * Notes:
 * Purpose: Member function sub_004bec00 (Engine_Runtime_CRT.cpp, 173 bytes) reads a 32-bit target/filter value from a resource/field reader object (arg2, e.g., a GFF/resource archive reader via je_res_00658620) using an opaque lookup key (arg1) and a constant string field label, then iterates through all elements owned by this object (count stored as a signed int32_t at offset +0x464). For each index i in [0, m_nCount), it fetches the entry via je_crt_004bd400(i); whenever the entry differs from the loaded value, it fetches the entry again via je_crt_004bd400(i) and passes it to je_crt_004bd8e0 (e.g., pruning, updating, or unregistering non-matching items).
 * 
 * Struct offsets and ABI: Uses MSVC __thiscall (this in ECX, 2 stack arguments cleaned with ret 0x8). Offset +0x464 holds signed int32_t m_nCount (tested with jle/jl). The temporary string label object (constructed via je_crt_006534b0 and destroyed via je_render_005a1a50) is 12 bytes (sub esp, 0xc at -0x18), requiring standard /EHsc fs:0x0 unwind registration (EH state 0 around je_res_00658620, reset to -1 before destruction). After enregistering arg2 into EBX, MSVC 7.1 reuses arg2's stack slot ([esp+0x2c] / +0xc) for the address-taken local savedValue. Compiled under /G7 tuning (add edi, 1 and lea esp, [esp+0x0] loop alignment).
 * 
 * Edge cases: If arg2 (reader) is null, the function returns immediately without constructing the temporary label or touching m_nCount. If m_nCount <= 0, the loop is skipped entirely. Because m_nCount is reloaded from [esi+0x464] on every iteration, je_crt_004bd8e0 may safely mutate the collection size, though GetItem(i) is invoked twice on non-matching entries and must be side-effect-free.
 */

#include "je_common.h"

struct FieldName {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    FieldName(const char* s);
    ~FieldName();
};

struct FieldReader {
    void ReadField(uint32_t key, const FieldName& name, uint32_t* outValue);
};

struct TargetClass {
    uint8_t pad_0[0x464];
    int32_t m_nCount;

    uint32_t GetItem(int32_t index);
    void RemoveOrProcess(uint32_t item);
    void sub_004bec00(uint32_t key, FieldReader* reader);
};

void TargetClass::sub_004bec00(uint32_t key, FieldReader* reader) {
    if (reader != 0) {
        uint32_t savedValue = 0;
        reader->ReadField(key, "field", &savedValue);
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (GetItem(i) != savedValue) {
                RemoveOrProcess(GetItem(i));
            }
        }
    }
}
