// Function: je_crt_004385b0
// Address:  0x004385b0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:19:31.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004385b0
/*
 * Notes:
 * Bounds-checked array accessor (`CExoRecordTable::GetRecordId`) that retrieves the leading 32-bit identifier field (`+0x00`) from a 24-byte (`0x18`) record stored in a `CExoArrayList`-style table, returning `-1` when the requested index is out of range.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 4 bytes via `ret 0x4`):
 * - `nIndex` (`[esp+0x8]` after `push esi`): signed 32-bit element index.
 * - Returns `int32_t`: `m_pElements[nIndex].m_nId` when `nIndex > -1 && nIndex < m_nCount`, or `-1` (`or eax, 0xffffffff`) otherwise.
 * 
 * Struct layout & algorithm:
 * - `+0x00` (`m_nCount`): signed count of valid records in the array.
 * - `+0x04` (`m_nAllocated`): allocated capacity.
 * - `+0x08` (`m_pElements`): pointer to contiguous 24-byte `CExoRecord` entries (indexed via `lea ecx, [esi+esi*2]; mov eax, [edx+ecx*8]`).
 * - Inside the bounds check, preserves the inlined `exobase.h` line `0x72b` (1835) assertion (`if (nIndex < 0)`) calling `g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`g_pExoBase` at `0x0076c588`, `m_pExoDebug` at `+0x08`, `Assert` at `0x006531f0`).
 * 
 * Codegen note: MSVC 7.1 does not eliminate the redundant `test esi, esi; jge` after `cmp esi, -1; jle`, preserving the exact assertion branch from the inlined `operator[]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* szFileName, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoRecord {
    int32_t m_nId;
    uint8_t m_pad04[0x14];
};

class CExoRecordTable {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    CExoRecord* m_pElements;

    int32_t GetRecordId(int32_t nIndex);
};

int32_t CExoRecordTable::GetRecordId(int32_t nIndex) {
    if (nIndex > -1 && nIndex < m_nCount) {
        if (nIndex < 0) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex].m_nId;
    }
    return -1;
}
