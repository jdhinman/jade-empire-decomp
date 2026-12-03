// Function: je_audio_006765c0
// Address:  0x006765c0 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:30:00.460Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006765c0
/*
 * Notes:
 * ### Overview
 * `sub_006765c0` (`CAudioEmitter::Refresh`) reloads an audio emitter's two stream handles (`m_p48`, `m_p4C`) and rebinds its target game object ID (`m_o2C`) by tag lookup (called from `sub_0066cb10`, `sub_0066e720`, and `sub_0066f490`).
 * 
 * ### Execution Flow
 * 1. Deletes and nulls `this->m_p48` and `this->m_p4C` via their virtual destructors.
 * 2. Calls `g_pAudioMgr->LoadStreams(m_n44, &m_p48, &m_p4C, &sTag)` (`sub_0066a7a0`). If both `m_p48` and `m_p4C` remain null, sets `m_o2C = g_oInvalidId` and returns.
 * 3. Extracts the active area index from `g_pApp->m_pA0->m_n11C` using a masked right-shift (`(m_n11C & mask) >> shift`, choosing between two mask/shift pairs via `g_nMaskFlag`) and calls `FindByTag(sTag.CStr(), nAreaIdx, 2)` (`sub_00461360`).
 * 4. If an object is found and passes virtual slot `+0x18` (`VFunc18`), binds `m_o2C = pObj->m_o08`; otherwise sets `m_o2C = g_oInvalidId`.
 * 
 * ### Modding Notes
 * - Sound emitters linked to named objects in an area resolve their target by tag (`sTag`) scoped to the active area index extracted from `g_pApp->m_pA0->m_n11C`.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
};

extern CObjectId g_oInvalidId;
extern uint32_t g_nMaskFlag;
extern uint32_t g_nMask1;
extern uint32_t g_nShift1;
extern uint32_t g_nMask2;
extern uint32_t g_nShift2;

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
    const char* CStr() const;
};

class CStream {
public:
    virtual ~CStream();
};

struct CAudioMgr {
    void LoadStreams(int32_t nId, CStream** pp48, CStream** pp4C, CString0C* pTag);
};

extern CAudioMgr* g_pAudioMgr;

class CGameObject {
public:
    int32_t m_n04;
    CObjectId m_o08;

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual int32_t VFunc18();
};

struct CObjectMgr {
    uint8_t m_pad00[0x11c];
    uint32_t m_n11C;

    uint32_t GetAreaIndex() const {
        if (m_n11C & g_nMaskFlag) {
            return (m_n11C & g_nMask1) >> g_nShift1;
        }
        return (m_n11C & g_nMask2) >> g_nShift2;
    }
    CGameObject* FindByTag(const char* sTag, uint32_t nIdx, int32_t nType);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CObjectMgr* m_pA0;
};

extern CAppManager* g_pApp;

class CAudioEmitter {
public:
    uint8_t m_pad00[0x2c];
    CObjectId m_o2C;
    uint8_t m_pad30[0x14];
    int32_t m_n44;
    CStream* m_p48;
    CStream* m_p4C;

    void SetObjectId(CObjectId id) { m_o2C = id; }
    void Refresh();
};

void CAudioEmitter::Refresh() {
    if (m_p48) {
        delete m_p48;
        m_p48 = 0;
    }
    if (m_p4C) {
        delete m_p4C;
        m_p4C = 0;
    }
    CString0C sTag;
    g_pAudioMgr->LoadStreams(m_n44, &m_p48, &m_p4C, &sTag);
    if (!m_p4C && !m_p48) {
        SetObjectId(g_oInvalidId);
        return;
    }
    CObjectMgr* pObjMgr = g_pApp->m_pA0;
    CGameObject* pObj = pObjMgr->FindByTag(sTag.CStr(), pObjMgr->GetAreaIndex(), 2);
    if (pObj && pObj->VFunc18()) {
        SetObjectId(pObj->m_o08);
        return;
    }
    SetObjectId(g_oInvalidId);
}
