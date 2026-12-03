// Function: je_crt_00695470
// Address:  0x00695470 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:40.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695470
/*
 * Notes:
 * Engine_Runtime_CRT.cpp virtual destructor `sub_00695470::~sub_00695470()` (VA 0x00695470, 193 bytes, __thiscall, 0 stack args) for a BioWare Aurora/Jade Empire resource helper derived from a polymorphic base (`ResHelperBase`). Object layout: `+0x00` vtable pointer (set to derived vtable on entry, then restored to base vtable during inlined base destruction), `+0x04` `int32_t m_bAutoRequest` (non-zero when an asynchronous resource request is active), `+0x08` `ResObject* m_pRes` (managed resource pointer whose vtable slot `+0x00` is the scalar deleting destructor and slot `+0x18` clears/detaches the resource), and `+0x0c..+0x1b` 16-byte `ResRef16 m_cResRef`. On entry, MSVC `/EHsc` sets up a standard `fs:0x0` SEH frame with a `0x14`-byte local frame (`[esp+0x4]` saved `this`, `[esp+0x8..+0x17]` 16-byte local `ResRef16`) and transitions unwind state to `0` so exceptions unwind into `ResHelperBase::~ResHelperBase()`. If `m_cResRef != ""` (`je_res_00654f00`), it invokes `m_pRes->ClearResource()` (vtable `+0x18`), constructs a named empty `ResRef16("")` (`je_res_00656c00`), and calls `SetResRef(emptyRef, 0)` (`je_crt_00694f60`). Transitioning unwind state back to `-1`, the inlined `ResHelperBase::~ResHelperBase()` restores the base vtable; if `m_pRes` is non-null, it cancels any active auto-request (`je_res_00657890`) and clears `m_bAutoRequest`, then calls `g_pExoResMan->ReleaseResObject(m_pRes)` (`je_res_00657dd0`). Edge case: if `ReleaseResObject` returns zero, the destructor reloads `m_pRes` (handling potential aliasing), invokes its virtual deleting destructor if non-null, and nulls `m_pRes`. Using a named local `ResRef16` backed by four 32-bit words matches the exact argument evaluation order and register allocation without triggering MSVC `/GS` stack cookie insertion.
 */

#include "je_common.h"

struct ResRef16 {
    uint32_t m_d0;
    uint32_t m_d1;
    uint32_t m_d2;
    uint32_t m_d3;
    ResRef16(const char* sz);
    int32_t operator!=(const char* sz) const;
};

class ResObject {
public:
    virtual ~ResObject();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void ClearResource();
    void CancelRequest();
};

class ResManager {
public:
    int32_t ReleaseResObject(ResObject* pRes);
};

extern ResManager* g_pExoResMan;

class ResHelperBase {
public:
    int32_t m_bAutoRequest;
    ResObject* m_pRes;

    virtual ~ResHelperBase() {
        if (m_pRes != 0) {
            if (m_bAutoRequest != 0) {
                m_pRes->CancelRequest();
                m_bAutoRequest = 0;
            }
            if (!g_pExoResMan->ReleaseResObject(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_00695470 : public ResHelperBase {
public:
    ResRef16 m_cResRef;

    void SetResRef(const ResRef16& ref, int32_t bAutoRequest);
    virtual ~sub_00695470();
};

sub_00695470::~sub_00695470() {
    if (m_cResRef != "") {
        m_pRes->ClearResource();
        ResRef16 emptyRef("");
        SetResRef(emptyRef, 0);
    }
}
