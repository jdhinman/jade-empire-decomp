// Function: je_game_00423a20
// Address:  0x00423a20 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:01:12.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423a20
/*
 * Notes:
 * Role & Subsystem:
 * CResGFF::WriteFieldCExoLocStringIfChanged(...) (BioWare_GameLogic.cpp, VA 0x00423a20, 57 bytes) conditionally serializes a localized string (`CExoLocString`) into a GFF struct field only when it differs from a supplied default `CExoLocString`, omitting unchanged defaults from save/module GFF files.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CResGFF*`): Target GFF writer instance.
 * - `pStruct` (`[esp+0x04]` on entry, `CResStruct*`): Destination GFF struct handle.
 * - `sValue` (`[esp+0x08]` on entry, `const CExoLocString&`): Candidate localized string to serialize (saved in `EDI`).
 * - `szFieldName` (`[esp+0x0c]` on entry, `const char*`): GFF field label.
 * - `sDefault` (`[esp+0x10]` on entry, `const CExoLocString&`): Default localized string to compare against (`m_nStrRef` at `+0x0c`).
 * 
 * Algorithm & Side Effects:
 * Invokes `CExoLocString::operator==` (`0x00654810`) on `sValue` and `sDefault`. If they match (non-zero return), immediately returns `1` without writing a field. Otherwise forwards `(pStruct, &sValue, szFieldName)` to `CResGFF::WriteFieldCExoLocString` (`0x006528c0`) and returns its 32-bit status code.
 * 
 * Compiler Codegen:
 * MSVC 7.1 pre-loads `sDefault` into `EAX` before pushing `ESI`/`EDI`, caches `this` in `ESI` and `&sValue` in `EDI`, and emits two clean `ret 0x10` epilogues (early `mov eax, 1` interleaved between `pop edi` and `pop esi` on the match path).
 */

#include "je_common.h"

struct CExoLocString {
    unsigned char m_pad00[0xc];
    uint32_t m_nStrRef;

    int32_t operator==(const CExoLocString& other) const;
};

struct CResStruct;

class CResGFF {
public:
    int32_t WriteFieldCExoLocString(CResStruct* pStruct, const CExoLocString* pValue, const char* szFieldName);
    int32_t WriteFieldCExoLocStringIfChanged(CResStruct* pStruct, const CExoLocString& sValue, const char* szFieldName, const CExoLocString& sDefault);
};

int32_t CResGFF::WriteFieldCExoLocStringIfChanged(
    CResStruct* pStruct,
    const CExoLocString& sValue,
    const char* szFieldName,
    const CExoLocString& sDefault)
{
    if (sValue == sDefault) {
        return 1;
    }
    return WriteFieldCExoLocString(pStruct, &sValue, szFieldName);
}
