// Function: je_ai_004da1e0
// Address:  0x004da1e0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:35:33.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004da1e0
/*
 * Notes:
 * __thiscall clip-time setter, ret 4, one float argument, uses x87. Semantics: the value 3.4028235e38f (FLT_MAX) means 'no time', so both int32 fields at this+0xa0 and this+0xa4 get -1; -FLT_MAX means 'unknown', giving -2 in both fields. Both comparisons compile to fld ds:FLT_MAX; fld [arg]; fucompp; fnstsw ax; test ah,0x44; jp, which is exactly the NaN-aware '==' compare, so the positives branch on equality. Any ordinary time value then goes through the animation driver object found at [0x76c924]+0xd0: StepA and StepB each take the raw float (x87 conversion inside the callee) and return an integer index; results live in EBX and EDI because both must survive the later calls. Range(&idxA,&idxB) is a normal __thiscall with two pointer outputs; note the compiler places idxA in the single push-ecx local slot and idxB in the now-dead incoming argument slot, so there is no second local and the frame is 4 bytes plus the pushed ESI. Finally Blend(idxA, idxB, stepA, stepB, &m_a0, &m_a4) is a six-argument __thiscall that sums (idxA+idxB) and (stepA+idxA), wraps both by the driver frame count and writes the pair back to this+0xa0/this+0xa4. The global manager is reloaded from 0x76c924 before every one of the three calls, so the source must spell out the full g_pAnimMgr->m_pDriver->Method chain at each call site instead of caching the driver pointer in a local.
 */

struct CAnimDriver
{
    char pad_0000[0x8];
    int  m_f08;
    int  m_f0c;
    char pad_0010[0x10];
    int  m_f20;
    int  m_f24;
    int  m_f28;
    char pad_002c[0xc];
    int  m_f38;
    int  m_f3c;

    int  StepA(float v);
    int  StepB(float v);
    void Range(int* pA, int* pB);
    void Blend(int base, int offB, int offC, int offD, int* pOutA, int* pOutB);
};

struct CAnimMgr
{
    char pad_0000[0xd0];
    CAnimDriver* m_pDriver;
};

extern CAnimMgr* g_pAnimMgr;

struct CClip
{
    char pad_0000[0xa0];
    int  m_a0;
    int  m_a4;

    void SetTime(float v);
};

void CClip::SetTime(float v)
{
    if (v == 3.4028234663852886e+38f)
    {
        m_a0 = -1;
        m_a4 = -1;
        return;
    }
    if (v == -3.4028234663852886e+38f)
    {
        m_a0 = -2;
        m_a4 = -2;
        return;
    }

    int stepA = g_pAnimMgr->m_pDriver->StepA(v);
    int stepB = g_pAnimMgr->m_pDriver->StepB(v);
    int idxA;
    int idxB;
    g_pAnimMgr->m_pDriver->Range(&idxA, &idxB);
    g_pAnimMgr->m_pDriver->Blend(idxA, idxB, stepA, stepB, &m_a0, &m_a4);
}
