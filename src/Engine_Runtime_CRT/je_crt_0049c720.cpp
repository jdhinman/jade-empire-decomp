// Function: je_crt_0049c720
// Address:  0x0049c720 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:36.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c720
/*
 * Notes:
 * Purpose: Initializes a local 32-bit handle/value to 0 and queries the subsystem manager at GlobalCtx+0x9c via je_crt_006948f0(&val). If that query returns 0, it fails early and returns -100 (0xffffff9c). Otherwise it invokes je_game_00424700(0x5c, val, -1, 0x40000000) on the manager at GlobalCtx+0xa0, calls je_crt_004be030() on the returned object, and returns 0. ABI & Codegen: Uses __stdcall (ret 0x8, 2 unused 4-byte stack arguments), __thiscall member calls on the +0x9c/+0xa0 managers and returned object, and inline accessors GetCtx()/GetMgrA()/GetMgrB() which cause MSVC 2003 to load the global context pointer into eax and &val into edx before moving [eax+0x9c] into ecx. Struct Offsets: GlobalCtx+0x9c = MgrA*, GlobalCtx+0xa0 = MgrB*. Edge Cases: Both __stdcall arguments are ignored; failure of je_crt_006948f0 returns -100 without invoking je_game_00424700 or je_crt_004be030.
 */

#include "je_common.h"

struct SubObj {
    void je_crt_004be030();
};

struct MgrA {
    int32_t je_crt_006948f0(int32_t* outVal);
};

struct MgrB {
    SubObj* je_game_00424700(int32_t a, int32_t b, int32_t c, int32_t d);
};

struct GlobalCtx {
    uint8_t pad[0x9c];
    MgrA* m_pMgrA;
    MgrB* m_pMgrB;
    inline MgrA* GetMgrA() { return m_pMgrA; }
    inline MgrB* GetMgrB() { return m_pMgrB; }
};

extern GlobalCtx* g_pGlobalCtx;
inline GlobalCtx* GetCtx() { return g_pGlobalCtx; }

int32_t __stdcall sub_0049c720(int32_t arg1, int32_t arg2) {
    int32_t val = 0;
    if (!GetCtx()->GetMgrA()->je_crt_006948f0(&val)) {
        return -100;
    }
    GetCtx()->GetMgrB()->je_game_00424700(0x5c, val, -1, 0x40000000)->je_crt_004be030();
    return 0;
}
