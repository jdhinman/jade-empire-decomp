// Function: je_crt_00642230
// Address:  0x00642230 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:47.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642230
/*
 * Notes:
 * Destructor for a derived CResHelper resource-handle class (called by its scalar deleting destructor at je_crt_006422f0). Object layout: +0x00 vtable pointer (set to the derived vtable on entry, then reset to the base CResHelper vtable during inlined base destruction), +0x04 m_bAutoRequest (int32_t flag indicating an active resource demand), +0x08 m_pRes (CRes* with virtual destructor at vtable +0x00 and derived cleanup method at vtable +0x18 / slot 6), +0x0C..+0x1B m_cResRef (16-byte CResRef), and +0x1C m_bLoaded (int32_t derived state flag). On destruction, if m_bLoaded is non-zero, it invokes m_pRes->ReleaseResource() via vtable +0x18 and clears m_bLoaded. Under MSVC .NET 2003 /O2 /Ob2 /EHsc, this virtual call can throw while the base subobject is still alive, producing the fs:0x0 SEH frame with unwind state 0 (preserving `this` at [esp+0x8] for base unwinding) before transitioning to state -1 and inlining CResHelper::~CResHelper(). Base teardown checks m_pRes != NULL, calls m_pRes->CancelRequest() (je_res_00657890, __thiscall) and clears m_bAutoRequest if non-zero, then calls g_pExoResMan->Release(m_pRes) (je_res_00657dd0, __thiscall). Edge cases: if m_pRes is null, base teardown exits immediately; if Release() returns non-zero (still managed by CExoResMan), deletion is skipped and m_pRes is not cleared; if Release() returns 0, `delete m_pRes` performs a null-checked scalar deleting destructor call (push 1; call [edx]) and sets m_pRes to null.
 */

#include "je_common.h"

struct CRes {
    virtual ~CRes();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void ReleaseResource();
    void CancelRequest();
};

struct CExoResMan {
    int32_t Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CResHelper {
    int32_t m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    virtual ~CResHelper() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->CancelRequest();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->Release(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

struct sub_00642230 : public CResHelper {
    int32_t m_bLoaded;

    virtual ~sub_00642230();
};

sub_00642230::~sub_00642230() {
    if (m_bLoaded != 0) {
        m_pRes->ReleaseResource();
        m_bLoaded = 0;
    }
}
