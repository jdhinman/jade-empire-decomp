// Function: je_res_00657d10
// Address:  0x00657d10 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:19:29.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657d10
/*
 * Notes:
 * CRes::CancelRequest (0x00657d10, 115 B) in exoresman.cpp (Resource_Scripting.cpp) cancels or releases an Aurora resource request on a CRes object via the global CExoResMan singleton, either deferring cancellation when active demands remain or invoking CExoResMan::FreeResourceData (0x00657580).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CRes* resource handle (null-checked defensively inside the method).
 * - nUnused (int, [esp+4]): unused stack parameter (ret 0x4).
 * - g_pExoResMan (CExoResMan*, 0x0076ad7c): global resource manager instance (asserted non-NULL at exoresman.cpp:0x475 via 0x005a3290).
 * - CRes fields: +0x04 unsigned short m_nDemandCount; +0x08 unsigned long m_nResId (top 2 bits encode storage class, 0x40000000 = non-owned/fixed resource); +0x0c unsigned char m_nFlagsLow (bits 0x04 | 0x10 = serviced/queued); +0x0d unsigned char m_nFlagsHigh (bit 0 = deferred cancel); +0x10 void* m_pData.
 * 
 * Algorithm & Side Effects:
 * - Checks g_pExoResMan != NULL (logging assertion at exoresman.cpp:0x475 and reloading g_pExoResMan if NULL).
 * - If this == NULL, returns immediately.
 * - If m_nDemandCount > 0, sets deferred-cancel bit 0x01 in m_nFlagsHigh (+0x0d) and returns.
 * - If (m_nResId & 0xc0000000) == 0x40000000, calls g_pExoResMan->FreeResourceData(this, 0).
 * - Otherwise, if (m_nFlagsLow & 0x14) != 0, calls FreeResourceData(this, m_pData != NULL ? 1 : 0).
 * 
 * Compiler Codegen & Modding Notes:
 * - Caching CExoResMan* pResMan = g_pExoResMan and reloading after the assertion block matches the exact ECX reload at L11 and tail-merged FreeResourceData(this, 0) call across all 37 instructions on first attempt.
 * - Modders debugging resource leaks or asynchronous asset cancellation can hook FreeResourceData (0x00657580) or monitor m_nDemandCount (+0x04).
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CRes;

class CExoResMan {
public:
    void FreeResourceData(CRes* pRes, int bFreeBuffer);
};

extern CExoResMan* g_pExoResMan;

class CRes {
public:
    unsigned char m_pad00[0x4];
    unsigned short m_nDemandCount;
    unsigned short m_pad06;
    unsigned long m_nResId;
    unsigned char m_nFlagsLow;
    unsigned char m_nFlagsHigh;
    unsigned short m_pad0e;
    void* m_pData;

    void CancelRequest(int nUnused);
};

void CRes::CancelRequest(int nUnused) {
    CExoResMan* pResMan = g_pExoResMan;
    if (pResMan == 0) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x475, ".\\exoresman.cpp", 0);
        pResMan = g_pExoResMan;
    }

    if (this != 0) {
        if (m_nDemandCount > 0) {
            m_nFlagsHigh |= 1;
            return;
        }

        if ((m_nResId & 0xc0000000) == 0x40000000) {
            pResMan->FreeResourceData(this, 0);
            return;
        }

        if ((m_nFlagsLow & 0x14) != 0) {
            if (m_pData != 0) {
                pResMan->FreeResourceData(this, 1);
            } else {
                pResMan->FreeResourceData(this, 0);
            }
        }
    }
}
