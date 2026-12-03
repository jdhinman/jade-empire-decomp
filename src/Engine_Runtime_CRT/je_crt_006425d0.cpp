// Function: je_crt_006425d0
// Address:  0x006425d0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:08.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006425d0
/*
 * Notes:
 * Purpose: Destructor for a derived BioWare resource-helper class (CResHelper subclass) that manages lifecycle cleanup of a CRes instance tracked by the global resource manager g_pExoResMan. Struct layout: +0x00 vftable pointer (overwritten first with derived vftable, then base vftable on transition to the inlined base destructor), +0x04 m_bDemanded (32-bit flag indicating an active resource demand), +0x08 m_pRes (CRes* pointer with virtual destructor at vtable +0x00 and a release/cleanup virtual hook at vtable +0x18), +0x0C..+0x1B m_resRef (16-byte CResRef), +0x1C m_bWatcherActive (32-bit flag gating the derived vtable +0x18 callback). Behavior and edge cases: If m_bWatcherActive is non-zero, calls m_pRes->vfunc_18() and clears m_bWatcherActive. Next, in the inlined base destructor, if m_pRes is non-null, it checks m_bDemanded and invokes CRes::ReleaseDemand (je_res_00657890) if set, clearing m_bDemanded. It then calls g_pExoResMan->Release(m_pRes) (je_res_00657dd0); only when that returns zero does it delete m_pRes via its scalar deleting destructor (vtable +0x00, flag 1) with a null reload check and clear m_pRes to null. ABI and codegen rationale: Standard __thiscall member destructor with /EHsc SEH unwind frame (fs:0x0) saving this at [esp+0x8] and transitioning EH state from 0 to -1 across the potentially throwing derived virtual call before inlining the base destructor.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void OnReleaseWatcher();
    void ReleaseDemand();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperBase {
public:
    int m_bDemanded;
    CRes* m_pRes;

    virtual ~CResHelperBase() {
        if (m_pRes != 0) {
            if (m_bDemanded != 0) {
                m_pRes->ReleaseDemand();
                m_bDemanded = 0;
            }
            if (g_pExoResMan->Release(m_pRes) == 0) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_006425d0 : public CResHelperBase {
public:
    CResRef m_resRef;
    int m_bWatcherActive;

    virtual ~sub_006425d0();
};

sub_006425d0::~sub_006425d0() {
    if (m_bWatcherActive != 0) {
        m_pRes->OnReleaseWatcher();
        m_bWatcherActive = 0;
    }
}
