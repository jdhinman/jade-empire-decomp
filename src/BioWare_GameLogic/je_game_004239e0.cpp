// Function: je_game_004239e0
// Address:  0x004239e0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:01:06.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004239e0
/*
 * Notes:
 * CResGFF::WriteFieldCExoStringIfNotDefault (VA 0x004239e0, 57 bytes) is a delta-serialization helper for BioWare Aurora GFF (Generic File Format) archives that skips writing a CExoString field when its value already matches a caller-supplied default string.
 * 
 * Calling convention and parameters: __thiscall on CResGFF (this in ECX) with four 32-bit stack arguments cleaned via ret 0x10:
 * - pStruct ([esp+0x4]): destination CResStruct* receiving the GFF field.
 * - pValue ([esp+0x8]): const CExoString* value to serialize.
 * - szLabel ([esp+0xc]): char* GFF field label string.
 * - pDefault ([esp+0x10]): const CExoString* default value for comparison.
 * 
 * Algorithm and side effects:
 * 1. Evaluates *pValue == *pDefault via CExoString::operator== (VA 0x00653860).
 * 2. If equal (non-zero), omits the GFF field from the serialized struct and returns 1 (success).
 * 3. Otherwise forwards (pStruct, pValue, szLabel) to CResGFF::WriteFieldCExoString (VA 0x00652820, GFF field type 0x0a) and returns its boolean status code in EAX.
 * 
 * Edge cases and codegen: pValue and pDefault are dereferenced unconditionally; null-pointer checks on pStruct and szLabel are deferred to WriteFieldCExoString. Under MSVC 7.1 /O2, this is preserved in ESI and pValue in EDI across the operator== call, and the early-return path restores EDI, sets EAX = 1, restores ESI, and exits with ret 0x10.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const CExoString& sOther) const;
};

class CResStruct;

class CResGFF {
public:
    int WriteFieldCExoString(CResStruct* pStruct, const CExoString* pValue, char* szLabel);
    int WriteFieldCExoStringIfNotDefault(CResStruct* pStruct, const CExoString* pValue, char* szLabel, const CExoString* pDefault);
};

int CResGFF::WriteFieldCExoStringIfNotDefault(CResStruct* pStruct, const CExoString* pValue, char* szLabel, const CExoString* pDefault) {
    if (*pValue == *pDefault) {
        return 1;
    }
    return WriteFieldCExoString(pStruct, pValue, szLabel);
}
