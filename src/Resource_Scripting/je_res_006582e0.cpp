// Function: je_res_006582e0
// Address:  0x006582e0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:53:46.033Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006582e0
/*
 * Notes:
 * C2DATableBase::GetCExoStringEntry(int nRow, int nColumn, CExoStringAssign* pValue) performs bounds-checked string cell lookup on an Aurora 2DA table (`Resource_Scripting.cpp`, callers `0x46a930`, `0x65ac30`).
 * 
 * Parameters and object layout:
 * - Implicit `this` (`ECX`): points to the `C2DATableBase` secondary base subobject at offset `+0x1c` within `C2DA` (following the 28-byte `CResHelper2DA` primary base).
 * - `+0x04`: `m_sDefaultString` (`CExoString` fallback value assigned on out-of-range lookup).
 * - `+0x10`: `m_nNumRows` (`int`, corresponds to `C2DA+0x2c`).
 * - `+0x14`: `m_nNumColumns` (`int`, corresponds to `C2DA+0x30`).
 * - Stack arguments (`ret 0xc`): `nRow` (`[esp+0x4]`), `nColumn` (`[esp+0x8]`), `pValue` (`[esp+0xc]`).
 * 
 * Algorithm and edge cases:
 * 1. Validates `0 <= nRow < m_nNumRows` and `0 <= nColumn < m_nNumColumns`.
 * 2. When both indices are in bounds, adjusts `this` by `-0x1c` (`static_cast<C2DA*>(this)`) and delegates to `C2DA::GetCExoStringEntryInternal` (`0x658240`), returning its boolean status.
 * 3. Otherwise assigns `*pValue = m_sDefaultString` via `CExoString::operator=` (`0x653700`) and returns `0`.
 * 
 * Codegen notes:
 * MSVC .NET 2003 (`/O2`) shrink-wraps `push esi`/`pop esi` inside the in-bounds branch because `EAX`, `ECX`, and `EDX` are all live (`nColumn`, `this`, `nRow`), leaving `ESI` to stage `pValue` before `add ecx, 0xffffffe4`.
 */

#include "je_common.h"

struct CExoStringAssign
{
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringAssign& operator=(const CExoStringAssign& rhs);
};

class CResHelper2DA
{
public:
    unsigned char m_pad00[0x1C];
};

class C2DA;

class C2DATableBase
{
public:
    unsigned char m_pad00[0x04];
    CExoStringAssign m_sDefaultString; // +0x04
    unsigned char m_pad0C[0x04];
    int m_nNumRows;                    // +0x10
    int m_nNumColumns;                 // +0x14

    int GetCExoStringEntry(int nRow, int nColumn, CExoStringAssign* pValue);
};

class C2DA : public CResHelper2DA, public C2DATableBase
{
public:
    int GetCExoStringEntryInternal(int nRow, int nColumn, CExoStringAssign* pValue);
};

int C2DATableBase::GetCExoStringEntry(int nRow, int nColumn, CExoStringAssign* pValue)
{
    if (nRow >= 0 && nRow < m_nNumRows && nColumn >= 0 && nColumn < m_nNumColumns)
    {
        return static_cast<C2DA*>(this)->GetCExoStringEntryInternal(nRow, nColumn, pValue);
    }

    *pValue = m_sDefaultString;
    return 0;
}
