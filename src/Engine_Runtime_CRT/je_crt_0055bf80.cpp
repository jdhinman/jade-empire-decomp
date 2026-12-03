// Function: je_crt_0055bf80
// Address:  0x0055bf80 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:26.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bf80
/*
 * Notes:
 * Purpose: Retrieves a 12-byte localized text value (likely CExoLocString or an equivalent three-dword BioWare string container) from the primary entry (index 0) of an embedded lookup table inside the owning object. If the lookup returns a valid record pointer, the field at offset +0x1b8 is copy-assigned into the local result before returning by value; otherwise an empty default-constructed object is returned.
 * 
 * Struct Offsets & Callees:
 * - Owner object (`this` in `ecx`): embedded table/list member at offset `+0xd4` (`je_crt_00521bd0` called as `__thiscall` with argument `0`).
 * - Returned record entry pointer (`eax`): 12-byte localized text member at offset `+0x1b8`.
 * - Value type (`LocalizedText`, 12 bytes): default constructor `je_crt_00653480`, copy constructor `je_crt_00653540`, copy assignment `je_crt_00653700`, and destructor `je_render_005a1a50`.
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 (`/O2 /EHsc`), returning a non-trivial 12-byte object by value uses a hidden `sret` pointer passed on the stack (callee-cleaned via `ret 0x4`) and returned in `eax`. Because cl.exe 13.10 does not perform NRVO, it allocates 16 bytes (`sub esp, 0x10`) for the 12-byte local object (`[esp+0x8]`) plus a 4-byte return-constructed bitmask (`[esp+0x4]`) used by the `/EHsc` SEH unwind handler (`fs:0x0`). State 1 tracks destruction of the local object, and upon copy-constructing `sret`, the flag is set to 1 and EH state transitions to 0 via a byte store before destroying the local temporary.
 * 
 * Edge Cases: Safely handles a null return from `GetEntry(0)` by skipping assignment and returning the default-initialized value; exception safety is guaranteed via SEH unwinding of both the local object and the hidden return slot.
 */

#include "je_common.h"

struct LocalizedText {
    uint32_t m_head;
    uint32_t m_strRef;
    uint32_t m_count;

    LocalizedText();
    LocalizedText(const LocalizedText& other);
    LocalizedText& operator=(const LocalizedText& other);
    ~LocalizedText();
};

struct RecordEntry {
    uint8_t pad_000[0x1b8];
    LocalizedText m_text;
};

struct RecordTable {
    RecordEntry* GetEntry(uint32_t index);
};

struct ObjectContainer {
    uint8_t pad_000[0xd4];
    RecordTable m_table;

    LocalizedText sub_0055bf80();
};

LocalizedText ObjectContainer::sub_0055bf80() {
    LocalizedText result;
    RecordEntry* entry = m_table.GetEntry(0);
    if (entry != 0) {
        result = entry->m_text;
    }
    return result;
}
