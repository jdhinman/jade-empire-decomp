// Function: je_game_00422fd0
// Address:  0x00422fd0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:31:08.835Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422fd0
/*
 * Notes:
 * CCameraRailController::BindPathAndEvaluate (VA 0x00422fd0, BioWare_GameLogic.cpp) rebinds a camera rail controller to a new target and scene if provided, resets internal playback state, activates the primary path track from the supplied path set, and computes the initial camera anchor position.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CCameraRailController instance; +0x38 CCameraAnchor m_anchor, +0x3C CCameraTarget* m_pTarget, +0x68..+0x78 five uint32_t playback state words, +0x88 CCameraPathSet* m_pPathSet, +0x8C CCameraPathTrack* m_pActiveTrack.
 * - Return value: Vector3 returned via hidden sret pointer at [esp+4] (ret 0x10).
 * - pPathSet ([esp+8]): CCameraPathSet* whose +0x00 points to the primary CCameraPathTrack*.
 * - pTarget ([esp+12]): optional CCameraTarget* (vtable +0xAC GetWorldPosition(Vector3*)).
 * - pScene ([esp+16]): optional CSceneObject* attached via DetachScene (0x005ddfe0), m_anchor.AttachScene (0x004227f0), and AttachScene (0x005ddf20).
 * - CCameraPathTrack +0x180 (int32_t m_nTrackMode): selects EvaluatePoint (1, 0x00404a10) vs ProjectPoint (else, 0x00404b00).
 * 
 * Algorithm & Side Effects:
 * 1. If both pTarget and pScene are non-null, detaches pScene, stores m_pTarget = pTarget, and attaches pScene to both m_anchor and this.
 * 2. Zeroes m_pActiveTrack and state fields +0x68..+0x78, binds m_pPathSet = pPathSet, initializes vResult = (0,0,0), and assigns m_pActiveTrack = pPathSet->m_pPrimaryTrack.
 * 3. If m_pActiveTrack is non-null, queries m_pTarget->GetWorldPosition(&vTargetPos), calls Initialize (0x00404860) and SetPlaybackPhase(0) (0x00404980), and computes vResult via EvaluatePoint(0, 0, &vResult) when m_nTrackMode == 1 or ProjectPoint(&vTargetPos, &vResult, 1) otherwise.
 * 4. Copies vResult into the hidden return buffer and returns its pointer in EAX.
 * 
 * Compiler Codegen Notes:
 * Using POD Vector3 avoids zero-initializing vTargetPos, while setting vResult fields before assigning m_pActiveTrack matches MSVC 7.1's exact interleaved scheduling around the zero-check branch.
 */

#include "je_common.h"

class CSceneObject;

class CCameraTarget {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42();
    virtual void GetWorldPosition(Vector3* pOutPos);
};

class CCameraPathTrack {
public:
    uint8_t m_pad00[0x180];
    int32_t m_nTrackMode;

    void Initialize();
    void SetPlaybackPhase(int32_t nPhase);
    void EvaluatePoint(int32_t nArg1, int32_t nArg2, Vector3* pOutPoint);
    void ProjectPoint(const Vector3* pRefPos, Vector3* pOutPoint, int32_t bClamp);
};

struct CCameraPathSet {
    CCameraPathTrack* m_pPrimaryTrack;
};

class CCameraAnchor {
public:
    void AttachScene(CSceneObject* pScene);
};

class CCameraRailController {
public:
    uint8_t m_pad00[0x38];
    CCameraAnchor m_anchor;
    uint8_t m_pad39[0x3];
    CCameraTarget* m_pTarget;
    uint8_t m_pad40[0x28];
    uint32_t m_nState68;
    uint32_t m_nState6C;
    uint32_t m_nState70;
    uint32_t m_nState74;
    uint32_t m_nState78;
    uint8_t m_pad7C[0xC];
    CCameraPathSet* m_pPathSet;
    CCameraPathTrack* m_pActiveTrack;

    void DetachScene(CSceneObject* pScene);
    void AttachScene(CSceneObject* pScene);

    Vector3 BindPathAndEvaluate(CCameraPathSet* pPathSet, CCameraTarget* pTarget, CSceneObject* pScene);
};

Vector3 CCameraRailController::BindPathAndEvaluate(CCameraPathSet* pPathSet, CCameraTarget* pTarget, CSceneObject* pScene) {
    if (pTarget && pScene) {
        DetachScene(pScene);
        m_pTarget = pTarget;
        m_anchor.AttachScene(pScene);
        AttachScene(pScene);
    }

    m_pActiveTrack = 0;
    m_nState78 = 0;
    m_nState70 = 0;
    m_nState74 = 0;
    m_nState6C = 0;
    m_nState68 = 0;
    m_pPathSet = pPathSet;

    Vector3 vResult;
    vResult.x = 0.0f;
    vResult.y = 0.0f;
    vResult.z = 0.0f;
    m_pActiveTrack = pPathSet->m_pPrimaryTrack;

    if (m_pActiveTrack) {
        Vector3 vTargetPos;
        m_pTarget->GetWorldPosition(&vTargetPos);
        m_pActiveTrack->Initialize();
        m_pActiveTrack->SetPlaybackPhase(0);
        if (m_pActiveTrack->m_nTrackMode == 1) {
            m_pActiveTrack->EvaluatePoint(0, 0, &vResult);
        } else {
            m_pActiveTrack->ProjectPoint(&vTargetPos, &vResult, 1);
        }
    }

    return vResult;
}
