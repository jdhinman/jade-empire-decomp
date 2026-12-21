// Function: je_game_0050b470
// Address:  0x0050b470 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:15:28.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050b470
/*
 * Notes:
 * Jade Empire engine helper in Resource_Scripting.cpp, __stdcall with two pointer arguments and ret 8. It first null-checks arg0 and calls its virtual slot 6 (vtable offset 0x18, ecx=this); a null object or null virtual result returns the global result code (dword_6F4E74). If arg1 is non-null it fetches the virtual result again, reads a 32-bit field at arg1+0xD8, and zero-initializes a local size. It then reaches an engine singleton through dword_76C928 (first field is the inner object), calls the direct method at 0x56 which returns another object, and calls a 3-argument method (field 0xD8, constant 14, address of the size local). When the reported size is positive it forwards (size, 0, field 0xD8, 0x40000000) to the virtual-result object. Next it reads dword_76C924, takes the object pointer at +0xA0, passes arg1+0x18 to a method, and if that returns non-null invokes a two-zero-argument method through the returned object's pointer at +0x358. Finally it resets a local and always returns the same global result code; the duplicated return in source explains the shared epilogue block entered from two branches.
 */

#include "je_common.h"

class CWorker;
class CInner2;
class CAtA0;
class CRes;
class CResHolder;

class CThing {
public:
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual CWorker* v6();
};

class CWorker {
public:
    void Sub4BE030(int nSize, int nB, int nD8, unsigned int nFlags);
};

class CInner {
public:
    CInner2* Sub65E030(int nCode);
};

class CInner2 {
public:
    void Sub658500(int nD8, int nConst, int* pSize);
};

class CFirst {
public:
    CInner* m_pInner;
};

class CAtA0 {
public:
    CRes* Sub4611B0(int* pField);
};

class CSecond {
public:
    char m_pad[0xA0];
    CAtA0* m_pA0;
};

class CResHolder {
public:
    void Sub440FD0(int nA, int nB);
};

class CRes {
public:
    char m_pad[0x358];
    CResHolder* m_pHolder;
};

class COther {
public:
    char m_pad0[0x18];
    int m_nField18;
    char m_pad1[0xD8 - 0x1C];
    int m_nD8;
};

extern CFirst* g_pFirst;
extern CSecond* g_pSecond;
extern int g_nResult;

int __stdcall sub_50B470(CThing* pThing, COther* pOther) {
    if (!pThing || !pThing->v6()) {
        return g_nResult;
    }
    if (pOther) {
        CWorker* pWorker = pThing->v6();
        int nD8 = pOther->m_nD8;
        int nSize = 0;
        CInner* pInner = g_pFirst->m_pInner;
        pInner->Sub65E030(0x56)->Sub658500(nD8, 14, &nSize);
        if (nSize > 0) {
            pWorker->Sub4BE030(nSize, 0, nD8, 0x40000000);
        }
        CRes* pRes = g_pSecond->m_pA0->Sub4611B0(&pOther->m_nField18);
        if (pRes) {
            pRes->m_pHolder->Sub440FD0(0, 0);
        }
        return g_nResult;
    }
    return g_nResult;
}
