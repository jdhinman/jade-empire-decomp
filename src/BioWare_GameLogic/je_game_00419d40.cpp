// Function: je_game_00419d40
// Address:  0x00419d40 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:30:47.593Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419d40
/*
 * Notes:
 * CDialogCamera::FocusOnSpeakers (0x00419d40, 403 B) in BioWare_GameLogic.cpp targets the conversation camera onto a speaker/listener pair, either snapping immediately or initiating a quaternion orientation blend.
 * 
 * Parameters & Key Struct Offsets (CDialogCamera):
 * - this (ECX -> ESI): CDialogCamera* instance.
 * - nSpeakerId (unsigned long, [esp+4]), nListenerId (unsigned long, [esp+8]): object IDs resolved via g_pAppManager->GetGameEngine()->GetGameObjectById (0x00461950).
 * - fBlendTime (float, [esp+0xc]): transition duration in seconds (<= 0.0f snaps immediately).
 * - bReset (int, [esp+0x10]): when non-zero, calls ResetCameraMode(0x100) (0x00419990).
 * - +0x38 (CCameraTransform* m_pTransform): vtable +0x24 SetOrientation(Quaternion), +0x2c GetOrientation().
 * - +0x40/+0x44: m_nSpeakerId / m_nListenerId; +0x48: m_qTargetOrientation (16 B); +0x58: m_qStartOrientation (16 B).
 * - +0x84: m_fBlendDuration; +0x88: m_nBlendElapsed; +0x98/+0x9c: cleared to 0.
 * - +0xcc/+0xd0: m_nPrevFlags / m_nFlags (bit 0x100 set).
 * - +0x224: m_vLastFocusPos (Vector3); +0x230: m_bHasFocusPos (set to 1).
 * 
 * Algorithm & Side Effects:
 * - Resolves speaker and listener CGameObject pointers, records both IDs and clears +0x98/+0x9c.
 * - Validates both objects and their spatial nodes (vtable +0x74); returns false if any is NULL.
 * - Computes the midpoint/focus Vector3 via ComputeFocusPosition (0x00418900) and calls AimAtPosition (0x00418760).
 * - If fBlendTime <= 0.0f, snaps m_pTransform->SetOrientation(m_qTargetOrientation); otherwise saves fBlendTime, zeros m_nBlendElapsed, and captures m_qStartOrientation = m_pTransform->GetOrientation().
 * - Optionally invokes ResetCameraMode(0x100), snapshots m_nPrevFlags, sets flag 0x100, recomputes m_vLastFocusPos, sets m_bHasFocusPos = 1, and returns true.
 * 
 * Compiler Codegen & Modding Notes:
 * - Returning Quaternion by value from virtual SetOrientation/GetOrientation and Vector3 by value from ComputeFocusPosition reproduces the exact 16-byte stack frame (sub esp, 0x10), hidden sret pointers, and bool return (mov eax, 1 vs xor al, al) across all 136 instructions.
 * - Modders customizing dialogue camera framing or blend speeds can hook this entry point to override fBlendTime or adjust m_qTargetOrientation.
 */

#include "je_common.h"

class CCameraTransform {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual Quaternion SetOrientation(Quaternion qOrient) = 0;
    virtual void Pad0a() = 0;
    virtual Quaternion GetOrientation() = 0;
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0a() = 0; virtual void Pad0b() = 0;
    virtual void Pad0c() = 0; virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1a() = 0; virtual void Pad1b() = 0;
    virtual void Pad1c() = 0;
    virtual void* GetSpatialNode() = 0;
};

class CGameEngine {
public:
    CGameObject* GetGameObjectById(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CDialogCamera {
public:
    unsigned char m_pad00[0x38];
    CCameraTransform* m_pTransform;
    unsigned char m_pad3c[0x4];
    unsigned long m_nSpeakerId;
    unsigned long m_nListenerId;
    Quaternion m_qTargetOrientation;
    Quaternion m_qStartOrientation;
    unsigned char m_pad68[0x1c];
    float m_fBlendDuration;
    int m_nBlendElapsed;
    unsigned char m_pad8c[0xc];
    int m_nField98;
    int m_nField9c;
    unsigned char m_pada0[0x2c];
    unsigned int m_nPrevFlags;
    unsigned int m_nFlags;
    unsigned char m_padd4[0x150];
    Vector3 m_vLastFocusPos;
    int m_bHasFocusPos;

    Vector3 ComputeFocusPosition(CGameObject* pSpeaker, CGameObject* pListener, int nMode);
    void AimAtPosition(Vector3 vPos, int nMode);
    void ResetCameraMode(int nFlag);
    bool FocusOnSpeakers(unsigned long nSpeakerId, unsigned long nListenerId, float fBlendTime, int bReset);
};

bool CDialogCamera::FocusOnSpeakers(unsigned long nSpeakerId, unsigned long nListenerId, float fBlendTime, int bReset) {
    CGameObject* pSpeaker = g_pAppManager->GetGameEngine()->GetGameObjectById(&nSpeakerId);
    CGameObject* pListener = g_pAppManager->GetGameEngine()->GetGameObjectById(&nListenerId);

    m_nSpeakerId = nSpeakerId;
    m_nListenerId = nListenerId;
    m_nField98 = 0;
    m_nField9c = 0;

    if (pSpeaker == 0 || pSpeaker->GetSpatialNode() == 0 || pListener == 0 || pListener->GetSpatialNode() == 0) {
        return false;
    }

    AimAtPosition(ComputeFocusPosition(pSpeaker, pListener, 0), 0);

    if (fBlendTime <= 0.0f) {
        m_pTransform->SetOrientation(m_qTargetOrientation);
    } else {
        m_fBlendDuration = fBlendTime;
        m_nBlendElapsed = 0;
        m_qStartOrientation = m_pTransform->GetOrientation();
    }

    if (bReset != 0) {
        ResetCameraMode(0x100);
    }

    m_nPrevFlags = m_nFlags;
    m_nFlags |= 0x100;
    m_vLastFocusPos = ComputeFocusPosition(pSpeaker, pListener, 0);
    m_bHasFocusPos = 1;
    return true;
}
