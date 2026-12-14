// Function: je_crt_0040ab40
// Address:  0x0040ab40 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:10:58.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040ab40
/*
 * Notes:
 * CTimedOperation::RecordStartTime queries the global high-resolution Exo timer for the current 64-bit timestamp and stores it at offset +0x50 of the object.
 * 
 * Subsystem & Parameters:
 * - Part of the Exo timing / utility subsystem (__thiscall, takes no explicit arguments, returns void).
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pExoBase (0x76C588) holds CExoTimer* m_pTimer at +0x04.
 * - CExoTimer::GetHighResolutionTime (0x653190) returns a 64-bit __int64 timestamp in edx:eax.
 * - CTimedOperation::m_nStartTime (__int64) resides at +0x50..+0x57.
 * 
 * Algorithm & Side Effects:
 * - Preserves esi, caches this in esi, calls g_pExoBase->m_pTimer->GetHighResolutionTime(), writes the low 32 bits (eax) to [esi+0x50] and the high 32 bits (edx) to [esi+0x54], restores esi, and returns.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), assigning a 64-bit __int64 return value directly to a member field emits mov [esi+0x50], eax; mov [esi+0x54], edx after the call, matching all 9 instructions identically.
 */

class CExoTimer {
public:
    __int64 GetHighResolutionTime();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimer* m_pTimer;
};

extern CExoBase* g_pExoBase;

class CTimedOperation {
public:
    unsigned char m_pad00[0x50];
    __int64 m_nStartTime;

    void RecordStartTime();
};

void CTimedOperation::RecordStartTime()
{
    m_nStartTime = g_pExoBase->m_pTimer->GetHighResolutionTime();
}
