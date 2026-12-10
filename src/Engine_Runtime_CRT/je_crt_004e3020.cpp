// Function: je_crt_004e3020
// Address:  0x004e3020 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:05:02.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3020
/*
 * Notes:
 * Subsystem: Party management and member readiness tracking (Engine_Runtime_CRT / CPartyGroup).
 * Role: CPartyGroup::AreAllMembersReady() scans the party member list to verify that at least one valid member is present and that every non-null member has its readiness flag set.
 * Parameters and struct layout:
 * - this (ecx): CPartyGroup instance. Embedded CExoArrayList<CPartyMemberState*> m_aMembers begins at +0x38 (m_nNum at +0x38, m_nArraySize at +0x3C, m_pElements at +0x40).
 * - CPartyMemberState::m_nReadyFlag (+0x14): 32-bit readiness indicator; 0 means the member is not ready.
 * Algorithm and edge cases:
 * Initializes bHasAny = 0 (ebx) and bAllReady = 1 (ebp). If m_aMembers.m_nNum <= 0, jumps directly to return 0. Otherwise iterates i from 0 to m_nNum - 1, indexing via CExoArrayList::operator[] which performs an explicit bounds check calling g_pExoDebug->m_pInternal->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) on out-of-range access. For each non-null member, clears bAllReady if m_nReadyFlag == 0 and sets bHasAny = 1. Returns 1 if both bHasAny and bAllReady are non-zero, and 0 otherwise.
 * Modding hooks and codegen details:
 * Modders adjusting party-ready gates or follower readiness checks can inspect m_nReadyFlag (+0x14) on each member entry. MSVC 7.1 keeps `this` in edi, loop index in esi, bHasAny in ebx, and bAllReady in ebp, preserving the inlined exobase.h assertion path inside the loop.
 */

#include "je_common.h"

class CExoDebugInternal {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoDebug {
public:
    unsigned char m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;

struct CPartyMemberState {
    unsigned char m_pad00[0x14];
    int m_nReadyFlag;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPartyGroup {
public:
    unsigned char m_pad00[0x38];
    CExoArrayList<CPartyMemberState*> m_aMembers;

    int AreAllMembersReady();
};

int CPartyGroup::AreAllMembersReady() {
    int bHasAny = 0;
    int bAllReady = 1;
    for (int i = 0; i < m_aMembers.m_nNum; ++i) {
        CPartyMemberState* pMember = m_aMembers[i];
        if (pMember != 0) {
            if (pMember->m_nReadyFlag == 0) {
                bAllReady = 0;
            }
            bHasAny = 1;
        }
    }
    if (bHasAny && bAllReady) {
        return 1;
    }
    return 0;
}
