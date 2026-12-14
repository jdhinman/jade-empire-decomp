// Function: je_crt_004d8e80
// Address:  0x004d8e80 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:36:54.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8e80
/*
 * Notes:
 * CResourceHandle::BindResource initializes a resource/audio binding object with an identifier, name string, and flags, then triggers its load routine and caches the resulting handle.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`, callee-cleaned `ret 0xC`): `CResourceHandle*` instance with `uint32_t m_nResourceId` at `0x2C`, embedded `CExoString` (`CStringHolder m_sResourceName`) at `0x30`, `uint32_t m_nFlags` at `0x3C`, and `uint32_t m_nStateHandle` at `0x58`.
 * - `nResourceId` (`[esp+0x4]`): 32-bit resource identifier stored at `this + 0x2C`.
 * - `rsResourceName` (`[esp+0x8]`): `const CStringHolder&` copied into `m_sResourceName` (`this + 0x30`) via `operator=` (`0x00653700`).
 * - `nFlags` (`[esp+0xC]`): 32-bit flags value stored at `this + 0x3C`.
 * 
 * Algorithm & Side Effects:
 * - Assigns `m_nResourceId = nResourceId`.
 * - Copies `rsResourceName` into `m_sResourceName` via `CExoString::operator=` (`0x00653700`).
 * - Assigns `m_nFlags = nFlags`.
 * - Calls `LoadResource(1)` (`0x00676190`) on `this` and stores the returned 32-bit handle/status in `m_nStateHandle` (`this + 0x58`).
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` saves `this` in `esi`, interleaves the `m_nResourceId` store (`[esi+0x2c]`) with the `lea ecx, [esi+0x30]` call setup for `operator=`, and similarly interleaves the `m_nFlags` store (`[esi+0x3c]`) with the `push 1; mov ecx, esi` setup for `LoadResource(1)`.
 */

#include "je_common.h"

struct CStringHolder {
    CExoString m_sValue;
    CStringHolder& operator=(const CStringHolder& rOther);
};

class CResourceHandle {
public:
    uint8_t m_pad00[0x2C];
    uint32_t m_nResourceId;
    CStringHolder m_sResourceName;
    uint32_t m_pad38;
    uint32_t m_nFlags;
    uint8_t m_pad40[0x18];
    uint32_t m_nStateHandle;

    uint32_t LoadResource(int32_t bAsync);
    void BindResource(uint32_t nResourceId, const CStringHolder& rsResourceName, uint32_t nFlags);
};

void CResourceHandle::BindResource(uint32_t nResourceId, const CStringHolder& rsResourceName, uint32_t nFlags) {
    m_nResourceId = nResourceId;
    m_sResourceName = rsResourceName;
    m_nFlags = nFlags;
    m_nStateHandle = LoadResource(1);
}
