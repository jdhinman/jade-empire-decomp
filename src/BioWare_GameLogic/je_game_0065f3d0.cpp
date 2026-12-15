// Function: je_game_0065f3d0
// Address:  0x0065f3d0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:41:24.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f3d0
/*
 * Notes:
 * Role & Subsystem:
 * Destructor CResHelper::~CResHelper in BioWare_GameLogic.cpp (Aurora Engine resource handle wrapper). Cancels any active automatic resource request and releases or destroys the managed CRes object through the global CExoResMan resource manager.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CResHelper* with layout:
 *   - +0x00: vftable pointer (restored to CResHelper vftable 0x710d90 upon destructor entry)
 *   - +0x04: int m_bAutoRequest (non-zero if an asynchronous/auto request is currently active on m_pRes)
 *   - +0x08: CRes* m_pRes (pointer to managed polymorphic resource object with virtual destructor at vtable slot 0)
 * - Global g_pExoResMan (0x76ad7c): pointer to CExoResMan singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Restores the object's vftable pointer to CResHelper's vftable and checks `m_pRes != NULL`.
 * 2. If `m_pRes` is non-null and `m_bAutoRequest != 0`, calls `m_pRes->CancelRequest()` (0x657890) and clears `m_bAutoRequest = 0`.
 * 3. Calls `g_pExoResMan->ReleaseResObjectIfNotServiced(m_pRes)` (0x657dd0).
 * 4. If the resource manager returns 0 (indicating the object was not retained/serviced by the cache), invokes `delete m_pRes` via its virtual scalar deleting destructor (`push 1; call [vftable+0]`) and sets `m_pRes = NULL`.
 * 
 * Edge Cases & Codegen Details:
 * - Safely no-ops if `m_pRes == NULL`; assumes `g_pExoResMan` is initialized when `m_pRes != NULL`.
 * - Compiled with MSVC 7.1 (/O2): __thiscall destructor saving ESI for `this`, interleaving the vftable store (`mov DWORD PTR [esi], <vftable>`) with the initial `test ecx, ecx` null check on `m_pRes`, and re-checking `m_pRes != NULL` before dispatching the virtual scalar deleting destructor (`push 1`).
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int ReleaseResObjectIfNotServiced(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    virtual ~CResHelper();
};

CResHelper::~CResHelper() {
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->ReleaseResObjectIfNotServiced(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
