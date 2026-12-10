// Function: je_game_004d8180
// Address:  0x004d8180 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:59:28.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8180
/*
 * Notes:
 * CObjectLink::ResolveAreaObject (VA 0x004d8180, 111 bytes, BioWare_GameLogic.cpp) extracts the encoded area index bitfield from a `CObjectId`, constructs the corresponding area object ID (type 7), and resolves the live `CGameObject*` from `CClientExoApp`.
 * 
 * Parameters & Layout:
 * - `this` (ECX): `CObjectLink` containing `CObjectId m_oidSource` at +0x08.
 * - Globals: `g_nOidAreaMask` (0x6e8340, `0x07F80000`), `g_nOidAreaShift` (0x6e8344, `19`), `g_nInvalidOidValue` (0x6e832c, `0xFFFFFFFF`), `g_nLookupSuccessCode` (0x6e8470), and `g_pAppManager->m_pClientExoApp` (+0xA0).
 * 
 * Algorithm & Side Effects:
 * 1. Copies `m_oidSource` via `CObjectId::operator=` (with self-assignment guard) and extracts `nAreaIndex = (oidSrc.m_nId & g_nOidAreaMask) >> g_nOidAreaShift`.
 * 2. Initializes `oidArea` to `g_nInvalidOidValue` and calls `CObjectId::Pack(nAreaIndex, 7, nAreaIndex, 0, 1, 1)` (0x4237b0).
 * 3. Calls `CClientExoApp::LookupObject(&oidArea, &pObj)` (0x4610b0) and returns `pObj` if the status byte equals `g_nLookupSuccessCode`, else `NULL` (compiled branchlessly via `sub al; neg al; sbb eax,eax; not eax; and eax,pObj`).
 * 
 * Modding & Codegen Notes:
 * Documents the bitfield layout of Jade Empire `CObjectId` area encoding (bits 19..26, type tag 7 for areas). Caching `pApp = g_pAppManager->m_pClientExoApp` matches MSVC 7.1's exact load scheduling.
 */

#include "je_common.h"

extern uint32_t g_nOidAreaMask;
extern uint32_t g_nOidAreaShift;
extern uint32_t g_nInvalidOidValue;
extern unsigned char g_nLookupSuccessCode;

struct CObjectId {
    uint32_t m_nId;

    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }

    void Pack(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
};

class CGameObject;

class CClientExoApp {
public:
    unsigned char LookupObject(const CObjectId* pOid, CGameObject** ppOutObj);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CObjectLink {
public:
    unsigned char m_pad00[0x08];
    CObjectId m_oidSource;

    CGameObject* ResolveAreaObject();
};

CGameObject* CObjectLink::ResolveAreaObject() {
    CObjectId oidSrc;
    oidSrc = m_oidSource;
    uint32_t nAreaIndex = (oidSrc.m_nId & g_nOidAreaMask) >> g_nOidAreaShift;
    CObjectId oidArea;
    oidArea.m_nId = g_nInvalidOidValue;
    oidArea.Pack(nAreaIndex, 7, nAreaIndex, 0, 1, 1);
    CGameObject* pObj;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    if (pApp->LookupObject(&oidArea, &pObj) == g_nLookupSuccessCode) {
        return pObj;
    }
    return 0;
}
