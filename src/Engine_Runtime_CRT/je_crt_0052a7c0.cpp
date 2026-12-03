// Function: je_crt_0052a7c0
// Address:  0x0052a7c0 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:52.823Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052a7c0
/*
 * Notes:
 * TimedTextManager::sub_0052a7c0 (__thiscall, 3 stack args, ret 0xc) enqueues a timed string entry onto the manager's internal entry list. Struct layout: this+0x04 holds float m_fCurrentTime (current simulation/display clock) and this+0x38 holds the entry container (TimedTextArray) whose Add method (je_crt_004064a0) takes a const pointer reference. Each allocated TimedTextEntry is 0x10 bytes: +0x00 float m_fExpireTime (initialized to 0.0f in the default constructor before being populated with m_fCurrentTime + fDuration), +0x04 ExoString m_sText (default-constructed via je_crt_00653480 and assigned via je_crt_00653700), and +0x0c trailing 4-byte field/padding. Behavior & edge cases: when bKeepExisting (arg3) is zero, FlushEntries (je_crt_0052a000) is first invoked with flag 0x10 and FLT_MAX (0x7f7fffff) to clear existing entries before adding the new one. If sText.m_sString is NULL or points to an empty string (sText.m_sString[0] == '\0'), the function returns early without allocating or appending; note that clearing still happens if bKeepExisting == 0 even when sText is empty. ABI & codegen rationale (MSVC .NET 2003 /O2 /EHsc): the SEH frame (fs:0x0, state 0 around je_crt_00653480, restored to -1 before operator=) is emitted naturally by operator new on TimedTextEntry because ExoString's default constructor may throw. Promoting m_fCurrentTime to double in the addition produces the exact x87 sequence fld [edi+0x04], push 0x10, fadd [esp+0x24], fstp [esp+0x28]. Passing pEntry alongside a void* const& parameter into an inlined initialization helper binds the compiler temporary to the +0x08 stack slot before ExoString::operator=, matching both the L40 stack spill and keeping pEntry live in esi for the integer-register float copy mov [esi], eax at L46.
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;

    ExoString();
    ExoString& operator=(const ExoString& rhs);
};

struct TimedTextEntry {
    float m_fExpireTime;
    ExoString m_sText;
    uint32_t m_nReserved;

    TimedTextEntry() : m_fExpireTime(0.0f) {}
};

struct TimedTextArray {
    void Add(void* const& entry);
};

struct TimedTextManager {
    uint32_t m_nPad00;
    float m_fCurrentTime;
    uint8_t m_aPad08[0x30];
    TimedTextArray m_entries;

    void FlushEntries(int flags, float maxTime);
    void InitAndAdd(TimedTextEntry* pEntry, void* const& pItem, const ExoString& sText, float fExpireTime) {
        pEntry->m_sText = sText;
        pEntry->m_fExpireTime = fExpireTime;
        m_entries.Add(pItem);
    }
    void sub_0052a7c0(const ExoString& sText, float fDuration, int bKeepExisting);
};

void TimedTextManager::sub_0052a7c0(const ExoString& sText, float fDuration, int bKeepExisting) {
    if (bKeepExisting == 0) {
        FlushEntries(0x10, 3.4028234663852886e+38f);
    }
    if (sText.m_sString == 0 || sText.m_sString[0] == '\0') {
        return;
    }
    float fExpireTime = (float)((double)m_fCurrentTime + fDuration);
    TimedTextEntry* pEntry = new TimedTextEntry();
    InitAndAdd(pEntry, pEntry, sText, fExpireTime);
}
