// Function: je_crt_00479980
// Address:  0x00479980 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:08:26.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479980
/*
 * Notes:
 * CConversationNode::GetCurrentEntryText() is a const getter method in Engine_Runtime_CRT.cpp that retrieves the text string of the currently selected entry from an internal fixed-stride entry array, returning an empty CExoString when the array is unallocated or the index is out of range.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CConversationNode instance.
 *   - +0x04: unsigned int m_nEntryCount (number of allocated entries).
 *   - +0x08: CConversationEntry* m_pEntries (contiguous array of 0x84-byte entry records).
 *   - +0x38: unsigned int m_nCurrentEntry (active unsigned entry index).
 * - Hidden return-value pointer ([esp+0x4]): Caller-allocated 12-byte CExoString return buffer passed on the stack per the MSVC x86 __thiscall non-trivial return-value ABI.
 * - Each 0x84-byte CConversationEntry contains a 12-byte CExoString m_sText at offset +0x60.
 * 
 * Algorithm & Side Effects:
 * 1. Checks that m_pEntries is non-null and performs an unsigned bounds check m_nCurrentEntry < m_nEntryCount.
 * 2. When valid, computes &m_pEntries[m_nCurrentEntry].m_sText (base + index * 0x84 + 0x60) and copy-constructs the return CExoString directly into the caller's hidden return slot.
 * 3. Otherwise, constructs an empty CExoString("") directly into the hidden return slot.
 * No object fields are modified; the only side effects are any heap allocations performed by CExoString's copy or C-string constructors.
 * 
 * Edge Cases & Codegen:
 * Because m_nCurrentEntry and m_nEntryCount are unsigned, negative indices wrap and fail the jae bounds check safely. Under MSVC 7.1 /O2 /Oy, returning a class with a non-trivial destructor emits a 4-byte stack slot (push ecx; mov [esp+0x4], 0) for the compiler's return-value construction tracking flag, strength-reduces the 0x84-byte stride to ((idx << 5) + idx) * 4, and returns the hidden return pointer in EAX with ret 0x4.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString(const char* pSource);
    CExoString(const CExoString& sOther);
    ~CExoString();
};

struct CConversationEntry {
    unsigned char m_pad00[0x60];
    CExoString m_sText;
    unsigned char m_pad6C[0x18];
};

class CConversationNode {
public:
    unsigned char m_pad00[0x04];
    unsigned int m_nEntryCount;
    CConversationEntry* m_pEntries;
    unsigned char m_pad0C[0x2C];
    unsigned int m_nCurrentEntry;

    CExoString GetCurrentEntryText() const;
};

CExoString CConversationNode::GetCurrentEntryText() const
{
    if (m_pEntries != 0 && m_nCurrentEntry < m_nEntryCount) {
        return m_pEntries[m_nCurrentEntry].m_sText;
    }
    return CExoString("");
}
