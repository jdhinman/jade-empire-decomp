// Function: je_crt_00479930
// Address:  0x00479930 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:07:59.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479930
/*
 * Notes:
 * CRecordList::GetCurrentEntryName (VA 0x00479930, 78 bytes, Engine_Runtime_CRT.cpp) retrieves a copy of the CExoString field at offset +0x3C from the currently selected 132-byte (0x84-byte) entry in a record list, or returns an empty CExoString ("") if the list buffer is unallocated or the current index is out of bounds.
 * 
 * Object layout and parameters:
 * - this (ECX): CRecordList* instance:
 *   - +0x04: unsigned int m_nEntryCount (number of valid entries in m_pEntries)
 *   - +0x08: CRecordEntry* m_pEntries (contiguous array of 0x84-byte CRecordEntry structs; each entry holds a CExoString at +0x3C)
 *   - +0x38: unsigned int m_nCurrentIndex (active selection index)
 * - Hidden return-value buffer ([esp+0x4] on entry, callee-cleaned via ret 0x4): pointer to caller-allocated CExoString storage, returned in EAX.
 * 
 * Algorithm and side effects:
 * 1. Checks m_pEntries (+0x08) != NULL; if NULL, jumps to the empty-string fallback.
 * 2. Compares m_nCurrentIndex (+0x38) against m_nEntryCount (+0x04) using an unsigned comparison (jae); if m_nCurrentIndex >= m_nEntryCount, jumps to the empty-string fallback.
 * 3. Computes &m_pEntries[m_nCurrentIndex].m_sName using stride 0x84 ((idx << 5) + idx) * 4 + 0x3C, and copy-constructs the return CExoString via CExoString::CExoString(const CExoString&) (VA 0x00653540).
 * 4. In the fallback branch, constructs an empty CExoString via CExoString::CExoString(const char*) (VA 0x006534b0) with "" (VA 0x006e1635).
 * 5. Returns the hidden return-slot pointer in EAX.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2 /EHsc):
 * - Because CExoString declares a non-trivial destructor (~CExoString), MSVC allocates a 4-byte stack slot (push ecx; mov [esp+0x4], 0) for the hidden return-object construction flag while omitting an SEH frame (no fs:[0] chain) since no local destructors require unwinding in either branch.
 * - The 132-byte element stride is strength-reduced to shl ecx, 5; add ecx, eax; lea edx, [edx + ecx*4 + 0x3c].
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString(const char* sSource);
    CExoString(const CExoString& sOther);
    ~CExoString();
};

struct CRecordEntry {
    unsigned char m_pad00[0x3c];
    CExoString m_sName;
    unsigned char m_pad44[0x40];
};

class CRecordList {
public:
    unsigned int m_nReserved00;
    unsigned int m_nEntryCount;
    CRecordEntry* m_pEntries;
    unsigned char m_pad0C[0x2c];
    unsigned int m_nCurrentIndex;

    CExoString GetCurrentEntryName();
};

CExoString CRecordList::GetCurrentEntryName()
{
    if (m_pEntries != 0 && m_nCurrentIndex < m_nEntryCount) {
        return m_pEntries[m_nCurrentIndex].m_sName;
    }
    return CExoString("");
}
