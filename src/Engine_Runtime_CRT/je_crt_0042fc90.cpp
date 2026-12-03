// Function: je_crt_0042fc90
// Address:  0x0042fc90 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:15.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042fc90
/*
 * Notes:
 * Purpose: Virtual destructor (~CExoResRefOwner) that tears down either a resource-manager-tracked CRes handle or an owned raw buffer. Struct offsets on `this` (ECX -> ESI): +0x00 vftable pointer (restored by destructor prologue), +0x1c CRes* m_pRes (with virtual destructor at slot 0 and callback/release hook at slot 6 / vtable+0x18), +0x68 int32_t m_bUseResMan flag, +0x70 void* m_pData. ABI & codegen rationale: Uses implicit __thiscall (0 stack args, plain ret). MSVC /O2 hoists cmp [esi+0x68],0 before storing the vftable at [esi], interleaves m_pData = 0 with loading m_pRes before calling vtable+0x18, and tail-duplicates the `pop esi; ret` epilogue for the then-branch. Declaring ReleaseRes returning int32_t produces `test eax, eax; jne`. Deleting m_pRes emits the standard scalar deleting destructor call (`push 1; call [edx]`) guarded by `test ecx, ecx`, whereas `free(m_pData)` in the else-branch emits a direct `__cdecl` call with `add esp, 4`. Edge cases: if m_bUseResMan is non-zero, m_pRes is assumed non-null for the vtable+0x18 call, while `delete m_pRes` includes a compiler-generated null guard when ReleaseRes returns 0; when m_bUseResMan is 0, m_pData may be null since CRT free handles NULL safely and resets m_pData to 0.
 */

#include "je_common.h"

extern "C" void __cdecl free(void*);

struct CRes {
    virtual ~CRes() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
};

struct CExoResMan {
    int32_t ReleaseRes(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CExoResRefOwner {
public:
    virtual ~CExoResRefOwner();
    uint8_t pad04[0x18];
    CRes* m_pRes;
    uint8_t pad20[0x48];
    int32_t m_bUseResMan;
    uint32_t pad6C;
    void* m_pData;
};

CExoResRefOwner::~CExoResRefOwner() {
    if (m_bUseResMan != 0) {
        m_pData = 0;
        m_pRes->v6();
        if (g_pExoResMan->ReleaseRes(m_pRes) == 0) {
            if (m_pRes) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    } else {
        free(m_pData);
        m_pData = 0;
    }
}
