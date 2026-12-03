// Function: je_game_0065f840
// Address:  0x0065f840 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:25.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f840
/*
 * Notes:
 * Purpose: Virtual C++ destructor for a CResHelper-derived game resource wrapper in BioWare_GameLogic.cpp (VA 0x0065F840, 168 bytes). When the derived object holds loaded parsed data (+0x20 != 0), it notifies the underlying CRes instance via virtual slot +0x18 (slot 6), resets the loaded flag, releases two dynamically allocated buffers at +0x2c and +0x30 via operator delete (je_crt_006b2306), unconditionally zeroes the primary buffer pointer at +0x2c, and runs the inlined CResHelper base destructor to cancel any active demand and return or delete the CRes object.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vtable pointer (set to derived vtable on entry, restored to CResHelper base vtable before base teardown).
 * - +0x04: int32_t m_bDemanded (active resource request/demand flag).
 * - +0x08: CRes* m_pRes (polymorphic resource handle; slot +0x00 is scalar deleting destructor, slot +0x18 is virtual cleanup/release callback, non-virtual je_res_00657890 cancels request).
 * - +0x0c..+0x1f: 20 bytes of base class payload (e.g. CResRef and padding).
 * - +0x20: int32_t m_bLoaded (non-zero when derived buffers are active).
 * - +0x24..+0x2b: derived class metadata fields.
 * - +0x2c: uint8_t* m_pBuf1 (primary heap buffer, deleted inside m_bLoaded guard and unconditionally nulled afterward).
 * - +0x30: uint8_t* m_pBuf2 (secondary heap buffer, deleted inside m_bLoaded guard).
 * 
 * ABI & Codegen Rationale:
 * - Standard MSVC .NET 2003 __thiscall virtual destructor (`this` in ECX, 0 stack arguments, plain `ret`).
 * - Under /O2 /Ob2 /Oy /EHsc, because CResHelper has a non-trivial destructor and the derived destructor body performs a potentially throwing virtual call (`m_pRes->vfunc18()`), MSVC emits a standard fs:0x0 SEH frame saving `this` at [esp+0x8], sets EH state to 0 before the derived body, and resets EH state to -1 right as the inlined base destructor begins.
 * - MSVC coalesces the two consecutive `__cdecl` `operator delete` stack cleanups into a single `add esp, 0x8`, and schedules `mov ecx, [esi+0x8]; cmp ecx, edi` ahead of `m_pBuf1 = 0`, EH state reset, and base vptr restoration to hide memory latency before the branch.
 * - Inside the base destructor, if `g_pExoResMan->ReturnResObject(m_pRes)` (je_res_00657dd0) returns 0, `delete m_pRes` emits a null check followed by a virtual deleting destructor call (`push 1; call [edx]`) and clears `m_pRes` to NULL.
 * 
 * Edge Cases:
 * - If m_bLoaded (+0x20) is zero, neither m_pRes->vfunc18() nor operator delete is called, though m_pBuf1 (+0x2c) is still unconditionally cleared to NULL.
 * - If m_pRes (+0x08) is NULL, the base destructor skips both CancelRequest and ReturnResObject and exits immediately.
 * - If ReturnResObject returns non-zero (resource still managed/cached by CExoResMan), m_pRes is neither deleted nor cleared in-place.
 */

#include "je_common.h"

struct CRes {
    virtual ~CRes();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0c();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    void CancelRequest();
};

struct CExoResMan {
    int32_t ReturnResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

struct CResHelper {
    int32_t m_bDemanded;
    CRes* m_pRes;
    uint32_t m_pad0c[5];

    virtual ~CResHelper() {
        if (m_pRes != 0) {
            if (m_bDemanded != 0) {
                m_pRes->CancelRequest();
                m_bDemanded = 0;
            }
            if (!g_pExoResMan->ReturnResObject(m_pRes)) {
                delete m_pRes;
                m_pRes = 0;
            }
        }
    }
};

struct sub_0065f840 : public CResHelper {
    int32_t m_bLoaded;
    uint32_t m_field24;
    uint32_t m_field28;
    uint8_t* m_pBuf1;
    uint8_t* m_pBuf2;

    virtual ~sub_0065f840();
};

sub_0065f840::~sub_0065f840() {
    if (m_bLoaded != 0) {
        m_pRes->vfunc18();
        m_bLoaded = 0;
        delete[] m_pBuf1;
        delete[] m_pBuf2;
    }
    m_pBuf1 = 0;
}
