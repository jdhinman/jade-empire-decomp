// Function: je_anim_004fb340
// Address:  0x004fb340 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:38:14.860Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb340
/*
 * Notes:
 * CAnimController::SetTimeScale (Animation_Skeleton.cpp, __thiscall, 312 B) toggles extreme animation time-dilation scaling across all active animation tracks, the active node, and the owner animation client.
 * 
 * Parameters & Key Struct Layout:
 * - `bForward` (`int32_t`, stack arg `[esp+0xc]`): non-zero selects `1e-6f` (`0x358637bd`, slow-down), zero selects `1e6f` (`0x49742400`, restore).
 * - `CGameApp`: `m_pAnimMgr` (`+0xa0`, `CAnimMgr*`).
 * - `CAnimMgr`: `m_dwTrackFlags` (`+0x11c`, masked by `g_dwTrackIndexMask` `0x07f80000` and shifted by `g_nTrackIndexShift` `0x13`).
 * - `CAnimNode`: `m_dTime` (`+0x190`, `double`), `m_pClient` (`+0x1c8`, `IAnimClient*` with `SetSpeed` at vtable `+0xf0`), `m_fTime` (`+0x570`, `float`).
 * 
 * Algorithm & Side Effects:
 * 1. Computes total track count across sub-tables 0 and 1 via `GetTrackCount(nIndex, 2, 0/1)`.
 * 2. Scales each track's `m_fTime` by `fScale` and mirrors the result to `m_dTime`.
 * 3. Repeats the scale on the active node, triggers `PlayAnim(0x49, bForward ? 1 : 0, -1, 2.0f)`, and notifies `GetOwnerNode()->m_pClient->SetSpeed(fScale, 3, 1)`.
 * 
 * Compiler Codegen:
 * Loading `pMgr2 = g_pGameApp->m_pAnimMgr` while `pActive` (`eax`) is still live before `fScale * pActive->m_fTime` prevents `g_pGameApp` from reusing `eax`, aligning MSVC 7.1's `eax/ecx/edx` round-robin phase across the entire tail.
 */

#include "je_common.h"

extern uint32_t g_dwTrackIndexMask;
extern int32_t g_nTrackIndexShift;

struct CAnimNode;
struct IAnimClient;

struct CAnimMgr {
    uint8_t m_pad0[0x11c];
    uint32_t m_dwTrackFlags;

    int32_t GetTrackCount(int32_t nIndex, int32_t nTable, int32_t nSub);
    CAnimNode *GetTrack(int32_t nIndex);
    CAnimNode *GetActiveNode();
    CAnimNode *GetOwnerNode();
};

struct CGameApp {
    uint8_t m_pad0[0xa0];
    CAnimMgr *m_pAnimMgr;
};

extern CGameApp *g_pGameApp;

struct IAnimClient {
    virtual int32_t V00(); virtual int32_t V01(); virtual int32_t V02(); virtual int32_t V03();
    virtual int32_t V04(); virtual int32_t V05(); virtual int32_t V06(); virtual int32_t V07();
    virtual int32_t V08(); virtual int32_t V09(); virtual int32_t V10(); virtual int32_t V11();
    virtual int32_t V12(); virtual int32_t V13(); virtual int32_t V14(); virtual int32_t V15();
    virtual int32_t V16(); virtual int32_t V17(); virtual int32_t V18(); virtual int32_t V19();
    virtual int32_t V20(); virtual int32_t V21(); virtual int32_t V22(); virtual int32_t V23();
    virtual int32_t V24(); virtual int32_t V25(); virtual int32_t V26(); virtual int32_t V27();
    virtual int32_t V28(); virtual int32_t V29(); virtual int32_t V30(); virtual int32_t V31();
    virtual int32_t V32(); virtual int32_t V33(); virtual int32_t V34(); virtual int32_t V35();
    virtual int32_t V36(); virtual int32_t V37(); virtual int32_t V38(); virtual int32_t V39();
    virtual int32_t V40(); virtual int32_t V41(); virtual int32_t V42(); virtual int32_t V43();
    virtual int32_t V44(); virtual int32_t V45(); virtual int32_t V46(); virtual int32_t V47();
    virtual int32_t V48(); virtual int32_t V49(); virtual int32_t V50(); virtual int32_t V51();
    virtual int32_t V52(); virtual int32_t V53(); virtual int32_t V54(); virtual int32_t V55();
    virtual int32_t V56(); virtual int32_t V57(); virtual int32_t V58(); virtual int32_t V59();
    virtual int32_t SetSpeed(float fScale, int32_t nMode, int32_t nSlot);
};

struct CAnimNode {
    uint8_t m_pad0[0x190];
    double m_dTime;
    uint8_t m_pad1[0x1c8 - 0x198];
    IAnimClient *m_pClient;
    uint8_t m_pad2[0x570 - 0x1cc];
    float m_fTime;

    int32_t PlayAnim(int32_t nAnim, int32_t bLoop, int32_t nFlags, float fSpeed);
};

struct CAnimController {
    void SetTimeScale(int32_t bForward);
};

void CAnimController::SetTimeScale(int32_t bForward) {
    float fScale = bForward ? 0.000001f : 1000000.0f;
    CAnimMgr *pMgr = g_pGameApp->m_pAnimMgr;
    int32_t nIndex = (pMgr->m_dwTrackFlags & g_dwTrackIndexMask) >> g_nTrackIndexShift;
    int32_t nCount = pMgr->GetTrackCount(nIndex, 2, 0);
    nCount += pMgr->GetTrackCount(nIndex, 2, 1);
    for (int32_t i = 0; i < nCount; i++) {
        CAnimNode *pNode = g_pGameApp->m_pAnimMgr->GetTrack(i);
        float fTime = fScale * pNode->m_fTime;
        pNode->m_fTime = fTime;
        pNode->m_dTime = fTime;
    }
    CAnimNode *pActive = g_pGameApp->m_pAnimMgr->GetActiveNode();
    CAnimMgr *pMgr2 = g_pGameApp->m_pAnimMgr;
    float fTime = fScale * pActive->m_fTime;
    pActive = pMgr2->GetActiveNode();
    pActive->m_fTime = fTime;
    pActive->m_dTime = fTime;
    if (bForward) {
        g_pGameApp->m_pAnimMgr->GetActiveNode()->PlayAnim(0x49, 1, -1, 2.0f);
    } else {
        g_pGameApp->m_pAnimMgr->GetActiveNode()->PlayAnim(0x49, 0, -1, 2.0f);
    }
    CAnimNode *pOwner = g_pGameApp->m_pAnimMgr->GetOwnerNode();
    pOwner->m_pClient->SetSpeed(fScale, 3, 1);
}
