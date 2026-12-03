// Function: je_res_00650060
// Address:  0x00650060 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:53.602Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650060
/*
 * Notes:
 * Purpose: Destructor for a derived CResHelper scripting resource wrapper in Resource_Scripting.cpp. When the derived loaded/serviced flag is set, it calls virtual slot 6 (vtable offset +0x18) on the managed CRes instance and clears the flag, then runs the inlined CResHelperBase destructor to cancel any active request and release the resource through the global resource manager (g_pExoResMan). Struct layout: +0x00 vtable pointer (set to the derived vtable on entry, then switched to the base vtable when base destruction begins), +0x04 int m_bAutoRequest (controls whether m_pRes->je_res_00657890() is invoked during teardown), +0x08 CRes* m_pRes (polymorphic resource with virtual destructor at vtable+0x00 and teardown hook at vtable+0x18), +0x0c..+0x1b CResRef m_cResRef (16-byte POD resource reference), +0x1c int m_bLoaded (derived state flag). ABI and codegen: Uses implicit __thiscall (this in ECX, 0 stack arguments). Under /EHsc, because the derived destructor body makes a potentially throwing virtual call while inheriting from a base class with a non-trivial inline destructor, MSVC emits a standard fs:0 SEH frame saving this at [esp+0x08], setting unwind state 0 across the derived body, and resetting state to -1 as the base destructor is inlined. Edge cases: If m_bLoaded is 0, vtable+0x18 is skipped without dereferencing m_pRes. If m_pRes is null, base teardown exits immediately. If g_pExoResMan->je_res_00657dd0(m_pRes) returns non-zero (still managed/owned), delete m_pRes and nulling m_pRes are bypassed; otherwise delete invokes the scalar deleting destructor (flag 1) with a null check and clears m_pRes.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    void je_res_00657890();
};

class CExoResMan {
public:
    int je_res_00657dd0(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperBase {
public:
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    virtual void OnResourceServiced();

    ~CResHelperBase() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->je_res_00657890();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->je_res_00657dd0(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_00650060 : public CResHelperBase {
public:
    int m_bLoaded;
    ~sub_00650060();
};

sub_00650060::~sub_00650060() {
    if (m_bLoaded != 0) {
        m_pRes->vfn6();
        m_bLoaded = 0;
    }
}
