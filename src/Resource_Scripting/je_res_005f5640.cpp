// Function: je_res_005f5640
// Address:  0x005f5640 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:54.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5640
/*
 * Notes:
 * Resource_Scripting.cpp virtual destructor (VA 0x005F5640, 146 bytes, __thiscall with `this` in ECX and 0 stack arguments) for a derived scripting resource helper class inheriting from `CResHelper`. Object layout: `+0x00` vtable pointer (initialized to the derived vtable on entry, then reset to the `CResHelper` base vtable before base cleanup), `+0x04` `int32_t m_bAutoRequest`, `+0x08` `CRes *m_pRes`, `+0x0C..+0x1B` `CResRef m_cResRef` (16-byte POD resource reference), and `+0x1C` `int32_t m_bDemanded` (derived class flag tracking active demanded resource data). Under MSVC .NET 2003 `/O2 /Ob2 /EHsc`, the destructor installs a standard `fs:0x0` SEH unwinding frame saving `this` on the stack with try-level `0` around the derived body so that if the virtual call `m_pRes->ReleaseData()` (vtable offset `+0x18`, slot 6) throws, the unwinder destroys the `CResHelper` base subobject; the EH state transitions back to `-1` upon entering the inlined `CResHelper::~CResHelper()` body. Behavior and edge cases: if `m_bDemanded` is non-zero, it invokes `m_pRes->ReleaseData()` and clears `m_bDemanded` to 0. Next, if `m_pRes` is non-null, it cancels any pending auto-request when `m_bAutoRequest != 0` via `CRes::CancelRequest()` (`je_res_00657890`) and zeroes `m_bAutoRequest`, then returns `m_pRes` to the global resource manager via `g_pExoResMan->ReturnResource(m_pRes)` (`je_res_00657dd0`). Only when `ReturnResource` returns 0 does it invoke `delete m_pRes` (null-checked virtual scalar deleting destructor at vtable `+0x00` with flag 1) and null `m_pRes`; a non-zero return skips deletion and exits immediately.
 */

#include "je_common.h"

struct CRes {
    virtual ~CRes();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void ReleaseData();

    void CancelRequest();
};

struct CExoResMan {
    int32_t ReturnResource(CRes *pRes);
};

extern CExoResMan *g_pExoResMan;

class CResHelper {
public:
    int32_t m_bAutoRequest;
    CRes *m_pRes;
    CResRef m_cResRef;

    virtual ~CResHelper() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->CancelRequest();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->ReturnResource(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_005f5640 : public CResHelper {
public:
    int32_t m_bDemanded;

    virtual ~sub_005f5640();
};

sub_005f5640::~sub_005f5640() {
    if (m_bDemanded != 0) {
        m_pRes->ReleaseData();
        m_bDemanded = 0;
    }
}
