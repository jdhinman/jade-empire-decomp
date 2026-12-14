// Function: je_game_00423920
// Address:  0x00423920 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:41.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423920
/*
 * Notes:
 * Subsystem & Role:
 * Copy assignment operator (`CAreaCameraHook::operator=`, adjacent to `camerahook` and `carea.h`) in `BioWare_GameLogic.cpp` that copies a 20-byte area camera-hook/layout entry consisting of an embedded `CExoString` at `+0x00` and two 32-bit fields at `+0x0c` and `+0x10`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, `const CAreaCameraHook& rOther` at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning `*this` in `EAX`):
 * - `+0x00..+0x0b` (`m_sHookName`): `CExoString` sub-object assigned via `0x00653700`.
 * - `+0x0c` (`m_nHookId`): 32-bit field copied before the string assignment.
 * - `+0x10` (`m_nHookFlags`): 32-bit field copied after the string assignment.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `ESI` and `EDI`, loads `rOther` into `EDI`, and caches `this` in `ESI`.
 * 2. Copies `rOther.m_nHookId` (`[edi+0xc]`) into `this->m_nHookId` (`[esi+0xc]`).
 * 3. Pushes `EDI` and invokes `CExoString::operator=` (`0x00653700`) on `this` (`ECX`).
 * 4. Copies `rOther.m_nHookFlags` (`[edi+0x10]`) into `this->m_nHookFlags` (`[esi+0x10]`), restores `EDI` and `ESI`, and returns `this` in `EAX`.
 * 
 * Compiler Codegen Notes:
 * Ordering `m_nHookId = rOther.m_nHookId;` ahead of `m_sHookName = rOther.m_sHookName;` followed by `m_nHookFlags = rOther.m_nHookFlags;` reproduces MSVC 7.1's exact 14-instruction, 33-byte assignment operator with zero stack delta.
 */

class CExoStringField {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nReserved;

    CExoStringField& operator=(const CExoStringField& rOther);
};

class CAreaCameraHook {
public:
    CExoStringField m_sHookName;
    int m_nHookId;
    int m_nHookFlags;

    CAreaCameraHook& operator=(const CAreaCameraHook& rOther);
};

CAreaCameraHook& CAreaCameraHook::operator=(const CAreaCameraHook& rOther) {
    m_nHookId = rOther.m_nHookId;
    m_sHookName = rOther.m_sHookName;
    m_nHookFlags = rOther.m_nHookFlags;
    return *this;
}
