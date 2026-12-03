// Function: je_game_0065f300
// Address:  0x0065f300 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:02.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f300
/*
 * Notes:
 * Purpose: Complete virtual destructor for a derived BioWare resource-helper class (sub_0065f300 in BioWare_GameLogic.cpp) inheriting from a CResHelper-style polymorphic base. It releases derived loaded data, runs derived teardown (je_crt_0065ead0), and executes the inlined base resource-release sequence.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vtable pointer (set to derived vtable on entry; switched to CResHelperBase vtable upon entering the inlined base destructor).
 * - +0x04: int32_t m_bDemanded — non-zero when a resource demand is active; cleared to 0 after invoking CRes::CancelRequest (je_res_00657890).
 * - +0x08: CRes* m_pRes — polymorphic resource object with virtual destructor at vtable +0x00 and a zero-argument data-release virtual method at vtable +0x18 (slot 6).
 * - +0x0c..+0x1f: 20 bytes of base/intermediate state (typically CResRef and padding).
 * - +0x20: int32_t m_bLoaded — derived loaded flag; when non-zero, invokes m_pRes->vfunc_18() and resets to 0.
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 (cl 13.10.3077) __thiscall destructor taking `this` in ECX with 0 stack arguments (plain `ret`). Under `/O2 /Ob2 /EHsc`, the compiler establishes an SEH frame (`fs:0x0`), stores `this` in the local unwind slot `[esp+0x8]`, enters EH state `0` so exceptions thrown during derived cleanup unwind into `~CResHelperBase()`, then resets EH state to `-1` and writes the base vtable as `~CResHelperBase()` is inlined.
 * 
 * Edge Cases: Derived cleanup assumes `m_pRes` is valid whenever `m_bLoaded != 0`. In the base teardown, `g_pExoResMan->Release(m_pRes)` (je_res_00657dd0) returns non-zero if the resource is still retained elsewhere; only on a `0` return does the destructor execute `delete m_pRes` (scalar deleting destructor with flag `1`) and null out `m_pRes`. Modders intercepting resource destruction should respect the non-zero return path to prevent double-frees.
 */

#include "je_common.h"

struct CRes {
    virtual ~CRes();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void ReleaseData();
    void CancelRequest();
};

struct CExoResMan {
    int Release(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperBase {
public:
    int32_t m_bDemanded;
    CRes* m_pRes;
    uint8_t m_pad[0x14];

    virtual ~CResHelperBase() {
        if (m_pRes != 0) {
            if (m_bDemanded != 0) {
                m_pRes->CancelRequest();
                m_bDemanded = 0;
            }
            if (g_pExoResMan->Release(m_pRes) == 0) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

class sub_0065f300 : public CResHelperBase {
public:
    int32_t m_bLoaded;

    void Cleanup();
    virtual ~sub_0065f300();
};

sub_0065f300::~sub_0065f300() {
    if (m_bLoaded != 0) {
        m_pRes->ReleaseData();
        m_bLoaded = 0;
    }
    Cleanup();
}
