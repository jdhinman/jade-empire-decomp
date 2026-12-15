// Function: je_res_00652600
// Address:  0x00652600 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:55:23.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652600
/*
 * Notes:
 * Writes an unsigned 32-bit integer (`DWORD`, GFF field type `4`) field into a BioWare Generic File Format (`CResGFF`) structure (`CResGFF::WriteFieldDWORD`, VA `0x00652600`, 76 bytes).
 * 
 * Parameters & Layout:
 * - `__thiscall` (`this` = `CResGFF*` in `ECX`, 3 stack arguments, `ret 0xc`).
 * - `pStruct` (`CResStruct*`, `[esp+0x4]`): target GFF struct handle containing `m_nStructIndex` at `+0x00`.
 * - `nValue` (`uint32_t`, `[esp+0x8]`): 32-bit unsigned value stored inline in the GFF field record.
 * - `szFieldID` (`const char*`, `[esp+0xc]`): 16-byte-max GFF field label string.
 * - `CResGFF+0x98`: `int m_bLoaded` flag indicating the GFF buffer is currently in read-only loaded form and must be converted before mutation.
 * - `CResGFFField+0x08`: `uint32_t m_nDataOrDataOffset` inline payload slot for simple <= 4-byte GFF field types.
 * 
 * Algorithm & Side Effects:
 * 1. Validates both `pStruct` and `szFieldID` are non-null, returning `0` on failure.
 * 2. If `m_bLoaded` (`this+0x98`) is non-zero, calls `InitializeForWriting()` (`0x6506b0`) to allocate and populate the mutable write-mode GFF tables (`0x38`-byte header and dynamic arrays).
 * 3. Calls `AddField(pStruct, szFieldID, 4)` (`0x651720`) to create or locate the field entry with GFF type `4` (`GFF_TYPE_DWORD`).
 * 4. If `AddField` returns `NULL`, returns `0`; otherwise writes `nValue` into `pField->m_nDataOrDataOffset` (`eax+0x8`) and returns `1`.
 * 
 * Codegen Notes:
 * - MSVC 7.1 `/O2` keeps `this` in `ECX` across the initial null checks so `InitializeForWriting()` is invoked without reloading `ECX`, then reloads `ECX` from `ESI` for `AddField`. Both failure paths share the tail `xor eax, eax` epilogue while the success path pops `EDI`/`ESI` before writing `[eax+0x8]`.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x98];
    int m_bLoaded;

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, const char* szFieldID, uint32_t nType);

    int WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldID);
};

int CResGFF::WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szFieldID) {
    if (!pStruct || !szFieldID) {
        return 0;
    }

    if (m_bLoaded) {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStruct, szFieldID, 4);
    if (!pField) {
        return 0;
    }

    pField->m_nDataOrDataOffset = nValue;
    return 1;
}
