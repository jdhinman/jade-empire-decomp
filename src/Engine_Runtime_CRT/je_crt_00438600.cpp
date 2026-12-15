// Function: je_crt_00438600
// Address:  0x00438600 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:29:35.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438600
/*
 * Notes:
 * Role and subsystem:
 * Bounds-checked table lookup `CExoEntryList::GetEntryValue` (Engine_Runtime_CRT.cpp) that retrieves the 32-bit value field at offset `+0x04` of a 24-byte `CExoTableEntry` element stored in a `CExoArrayList`-layout container.
 * 
 * Struct layout and offsets:
 * - `CExoEntryList` (`CExoArrayList<CExoTableEntry>`):
 *   - +0x00 (4 bytes): `int m_nNumElements` — current active element count.
 *   - +0x04 (4 bytes): `int m_nArraySize` — allocated element capacity.
 *   - +0x08 (4 bytes): `CExoTableEntry* m_pElements` — contiguous array of 24-byte (`0x18`) entries.
 * - `CExoTableEntry` (sizeof = 24 bytes):
 *   - +0x04 (4 bytes): `int m_nValue` — returned integer value.
 * - `g_pExoBase` (0x0076c588): global `CExoBase*` singleton with `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Parameters and return value (`__thiscall`, `ret 0x4`):
 * - `nIndex` (esp+0x04, `int`): element index to look up.
 * - Returns `m_pElements[nIndex].m_nValue` if `nIndex > -1 && nIndex < m_nNumElements`, otherwise returns `-1` (`0xFFFFFFFF`).
 * 
 * Compiler codegen details:
 * Writing the outer guard as `nIndex > -1 && nIndex < m_nNumElements` (`cmp esi, -1; jle; cmp esi, [edi]; jge`) while indexing through the inlined `operator[]` containing `if (nIndex < 0) g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` reproduces MSVC 7.1's exact retained `test esi, esi; jge` check (since MSVC 7.1 does not fold `nIndex < 0` after `nIndex > -1`) and 24-byte indexing via `lea ecx,[esi+esi*2]; mov eax,[edx+ecx*8+4]`.
 */

#include "je_common.h"

class CExoDebug
{
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase
{
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoTableEntry
{
    int m_nKey;
    int m_nValue;
    unsigned char m_pad08[0x10];
};

class CExoEntryList
{
public:
    int m_nNumElements;
    int m_nArraySize;
    CExoTableEntry* m_pElements;

    CExoTableEntry& operator[](int nIndex)
    {
        if (nIndex < 0)
        {
            g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    int GetEntryValue(int nIndex);
};

int CExoEntryList::GetEntryValue(int nIndex)
{
    if (nIndex > -1 && nIndex < m_nNumElements)
    {
        return (*this)[nIndex].m_nValue;
    }
    return -1;
}
