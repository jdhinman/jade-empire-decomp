// Function: je_crt_00641b20
// Address:  0x00641b20 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:06:09.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641b20
/*
 * Notes:
 * Derived resource-helper destructor (VA 0x00641B20, 176 bytes, __thiscall with this in ECX and 0 stack arguments) in Engine_Runtime_CRT.cpp, called by its scalar deleting destructor at 0x00641BD0. Class layout: +0x00 vtable pointer (set to derived vtable on entry and overwritten with base CResHelperBase vtable upon entering the inlined base destructor), +0x04 m_bAutoRequest (int32_t flag indicating whether m_pRes holds an active demand/reference), +0x08 m_pRes (CRes* resource pointer), +0x0C..+0x1B m_cResRef (16-byte CResRef), and +0x1C m_bRegistered (int32_t derived state flag). Under /EHsc, MSVC emits a standard fs:0 SEH unwind frame (local_frame=0x14: 4 bytes saving `this` at [esp+0x8] for base-class unwind plus 16 bytes for the local CResRefVal at [esp+0x0c]) with try-level 0 during the derived body and -1 before the inlined base destructor. If m_bRegistered (+0x1C) is non-zero, it invokes m_pRes vtable slot +0x18 (index 6, CancelRequest/unregister), clears +0x1C, constructs an empty 16-byte resref via je_res_00656c00(""), and calls je_crt_006418e0(&emptyRef, 1) to reset the resref. The inlined base destructor then checks m_pRes (+0x08): if non-null, it releases demand via je_res_00657890 when +0x04 is non-zero (clearing +0x04), asks the global resource manager (g_pExoResMan) to free the resource via je_res_00657dd0(m_pRes), and if Free returns 0 it invokes the virtual deleting destructor (vtable slot +0x00, flag 1) on m_pRes when non-null and zeroes +0x08. Edge cases: null m_pRes short-circuits the base cleanup cleanly; when g_pExoResMan->Free returns non-zero, ownership remains managed and m_pRes is not deleted or nulled.
 */

#include "je_common.h"

struct CResRefVal {
    uint32_t m_data[4];
    CResRefVal(const char* s);
};

struct CRes {
    virtual ~CRes();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void CancelRequest();
    void Release();
};

struct CExoResMan {
    int32_t Free(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CResHelperBase {
    int32_t m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRefVal* pResRef, int32_t bSetAutoRequest);

    virtual ~CResHelperBase() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->Release();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->Free(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

struct sub_00641b20 : public CResHelperBase {
    int32_t m_bRegistered;
    virtual ~sub_00641b20();
};

sub_00641b20::~sub_00641b20() {
    if (m_bRegistered != 0) {
        m_pRes->CancelRequest();
        m_bRegistered = 0;
        CResRefVal emptyRef("");
        SetResRef(&emptyRef, 1);
    }
}
