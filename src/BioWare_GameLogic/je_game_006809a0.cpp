// Function: je_game_006809a0
// Address:  0x006809a0 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:20.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006809a0
/*
 * Notes:
 * Purpose: Virtual destructor for a CResHelper-derived resource handle class in BioWare_GameLogic.cpp. When destroyed, it clears its derived loaded state and dumps the resource payload before running the inlined base CResHelper teardown to cancel pending requests and release the underlying CRes object through CExoResMan.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vftable pointer (set to derived vtable on entry, then restored to CResHelper vtable upon entering the inlined base destructor).
 * - +0x04: int32_t m_bAutoRequest (non-zero when an asynchronous resource request is active and must be cancelled via je_res_00657890 / CRes::CancelRequest).
 * - +0x08: CRes* m_pRes (pointer to the managed resource object; vtable slot +0x00 is virtual ~CRes() scalar deleting destructor, and slot +0x18 is Dump()).
 * - +0x0c..+0x1b: CResRef m_cResRef (16-byte BioWare resource reference, placing the first derived member cleanly at +0x1c).
 * - +0x1c: int32_t m_bLoaded (derived state flag; when non-zero, cleared to 0 before calling m_pRes->Dump()).
 * 
 * ABI & Codegen Rationale:
 * - Standard MSVC .NET 2003 __thiscall destructor (this in ECX, 0 stack args, plain ret). Under /EHsc, MSVC installs an fs:0x0 SEH unwind frame storing this at [esp+0x8] and setting unwind state 0 across the derived body so CResHelper::~CResHelper() still runs if m_pRes->Dump() throws, then transitions state to -1 as the inlined base destructor begins.
 * - Both CRes::CancelRequest (je_res_00657890) and CExoResMan::ReleaseResObject (je_res_00657dd0, invoked on global g_pExoResMan) use __thiscall. With /O2 /Ob2, MSVC keeps zero in EDI throughout and schedules the m_pRes load ahead of the vtable/EH-state stores.
 * 
 * Edge Cases:
 * - If m_bLoaded is 0, m_pRes->Dump() is skipped; note that when m_bLoaded is non-zero, m_pRes is assumed non-null.
 * - If m_pRes is null in the base destructor, both CancelRequest and ReleaseResObject are skipped.
 * - If ReleaseResObject returns non-zero (resource still referenced or managed by CExoResMan), delete m_pRes is bypassed and m_pRes is not overwritten with null; only when ReleaseResObject returns 0 does the destructor invoke the virtual scalar deleting destructor (push 1; call [vtable+0x0]) and clear m_pRes to 0.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    virtual int32_t GetFixedResourceSize();
    virtual int32_t GetFixedResourceDataOffset();
    virtual int32_t OnResourceFreed();
    virtual int32_t OnResourceServiced();
    virtual void OnResourceDemanded();
    virtual void Dump();

    void CancelRequest();
};

class CExoResMan {
public:
    int32_t ReleaseResObject(CRes* res);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int32_t m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    virtual ~CResHelper() {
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

class sub_006809a0 : public CResHelper {
public:
    int32_t m_bLoaded;

    virtual ~sub_006809a0();
};

sub_006809a0::~sub_006809a0() {
    if (m_bLoaded != 0) {
        m_bLoaded = 0;
        m_pRes->Dump();
    }
}
