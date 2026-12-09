// Function: je_crt_005514e0
// Address:  0x005514e0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T02:30:17.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005514e0
/*
 * Notes:
 * Forwarding method: loads a provider at this+0x28, calls its first virtual slot with 0x5E, and calls Release on the result; two unused thiscall args explain ret 0x8.
 */

#include "je_common.h"

class CResult {
public:
    void Release();
};

class CProvider {
public:
    virtual CResult* Get(int id);
};

class CHolder {
public:
    char m_pad0[0x28];
    CProvider* m_provider;   // +0x28
    void Do(int a, int b);
};

void CHolder::Do(int a, int b)
{
    CResult* r = m_provider->Get(0x5e);
    r->Release();
}
