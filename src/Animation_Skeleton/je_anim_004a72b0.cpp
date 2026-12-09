// Function: je_anim_004a72b0
// Address:  0x004a72b0 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:08:42.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a72b0
/*
 * Notes:
 * Role / Subsystem:
 * `CScriptTableResRefs::ReadScriptSlot` reads a `CResRef` field from a BioWare GFF struct (`CResGFF::ReadFieldCResRef`) and stores a newly heap-allocated copy into a pointer-array slot when the ResRef is non-empty, or `NULL` otherwise. Called by object/creature GFF loaders (`0x004A6130`, `0x004A68D0`, `0x004A73A0`, `0x004A74D0`, `0x004A79A0`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CScriptTableResRefs` (`CExoResRef* m_apResRefs[]` starting at `+0x0`).
 * - Stack arguments (`ret 0x10`):
 *   - `nSlotIndex` (`+0x04`): array index in `m_apResRefs`.
 *   - `pResGFF` (`+0x08`): `CResGFF*` resource reader.
 *   - `pStruct` (`+0x0C`): `CResStruct*` GFF structure handle.
 *   - `szFieldName` (`+0x10`): GFF field label string.
 * - `CExoResRef` (16 bytes, `char m_resRef[16]`): default ctor (`0x00654D20`), `const char*` converting ctor (`0x00656C00`), by-value `operator=` (`0x00655020`), and `IsValid()` (`0x00654ED0`).
 * - Callees: `CResGFF::ReadFieldCResRef` (`0x00651DB0`), `operator new` (`0x006B27AA`), `__security_check_cookie` (`0x006B2A40`).
 * 
 * Algorithm & Compiler Codegen:
 * Constructs local `resVal` and `bSuccess = 0`, calls `ReadFieldCResRef(pStruct, szFieldName, &bSuccess)` using the implicit-conversion default argument `const CExoResRef& defaultVal = ""`, assigns into `resVal`, and allocates `new CExoResRef(resVal)` (copying 4 dwords when non-null) if `resVal.IsValid()`, else stores `NULL`, returning `bSuccess`. Using the implicit `""` conversion (rather than explicit `CExoResRef("")`) produces both the exact `0x48`-byte `/GS` slot order (`bSuccess`, temp default, read temp, assign temp, `resVal`, cookie) and `lea eax, [esp+0x8]; push eax`, matching all 71 instructions cleanly.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];

    CExoResRef();
    CExoResRef(const char* szName);
    CExoResRef operator=(const CExoResRef& rhs);
    int32_t IsValid() const;
};

struct CResStruct;

struct CResGFF {
    CExoResRef ReadFieldCResRef(
        CResStruct* pStruct,
        const char* szFieldName,
        int32_t* pbSuccess,
        const CExoResRef& defaultVal = "");
};

struct CScriptTableResRefs {
    CExoResRef* m_apResRefs[1];

    int32_t ReadScriptSlot(int32_t nSlotIndex, CResGFF* pResGFF, CResStruct* pStruct, const char* szFieldName);
};

int32_t CScriptTableResRefs::ReadScriptSlot(int32_t nSlotIndex, CResGFF* pResGFF, CResStruct* pStruct, const char* szFieldName) {
    CExoResRef resVal;
    int32_t bSuccess = 0;

    resVal = pResGFF->ReadFieldCResRef(pStruct, szFieldName, &bSuccess);
    if (resVal.IsValid()) {
        m_apResRefs[nSlotIndex] = new CExoResRef(resVal);
    } else {
        m_apResRefs[nSlotIndex] = 0;
    }

    return bSuccess;
}
