// Function: je_ui_004373d0
// Address:  0x004373d0 (302 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:30:27.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004373d0
/*
 * Notes:
 * Triggers a directional movement animation on the associated CCreatureActor based on nMoveDir (-4..-1) and current movement speed m_fMoveSpeed (UI_GUI_Menus.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (int nMoveDir), returning void (ret 0x4).
 * - CMovementAnimDriver: CCreatureActor* m_pActor at +0x04, float m_fMoveSpeed at +0x14.
 * - CCreatureActor: CAnimPlayback* m_pAnimPlayback at +0x358.
 * - Local 0x40-byte SAnimPlayParams initialized with m_nAnimId=-1, m_nSubAnimId=-1, m_nFlags=0, m_bBlend=0, m_fSpeed=1.0f, m_nStartFrame=0, m_nEndFrame=0, m_bLoop=1, m_nCategory=0xb, m_nPriority=0, and 6 zeroed trailing fields.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pActor == NULL.
 * 2. Initializes SAnimPlayParams and resets animation slot 0x1b via m_pActor->SetAnimFlag(0x1b, 0, -1, 2.0f).
 * 3. Dispatches on nMoveDir via a 4-entry jump table (-4..-1):
 *    - case -2: enables slot 0x1b with state 1 and selects anim 0x59.
 *    - case -1: enables slot 0x1b with state 1 and selects anim 0x57 if m_fMoveSpeed < 4.5f, else 0xb7.
 *    - case -3: enables slot 0x1b with state 0 and selects anim 0x5b.
 *    - case -4: enables slot 0x1b with state 0 and selects anim 0x5a.
 * 4. Submits the populated SAnimPlayParams to m_pActor->m_pAnimPlayback->QueueAnimEvent(&params, 0).
 */

#include "je_common.h"

struct SAnimPlayParams {
    int m_nAnimId;
    int m_nSubAnimId;
    int m_nFlags;
    uint8_t m_bBlend;
    float m_fSpeed;
    int m_nStartFrame;
    int m_nEndFrame;
    int m_bLoop;
    int m_nCategory;
    int m_nPriority;
    int m_aExtra[6];

    SAnimPlayParams()
        : m_nAnimId(-1), m_nSubAnimId(-1), m_nFlags(0), m_bBlend(0),
          m_fSpeed(1.0f), m_nStartFrame(0), m_nEndFrame(0), m_bLoop(1) {
        m_aExtra[0] = 0;
        m_aExtra[1] = 0;
        m_aExtra[2] = 0;
        m_aExtra[3] = 0;
        m_aExtra[4] = 0;
        m_aExtra[5] = 0;
    }
};

struct CAnimPlayback {
    void QueueAnimEvent(SAnimPlayParams* pParams, int bImmediate);
};

struct CCreatureActor {
    unsigned char m_pad00[0x358];
    CAnimPlayback* m_pAnimPlayback;

    void SetAnimFlag(int nSlot, int bEnable, int nState, float fBlendTime);
};

class CMovementAnimDriver {
public:
    unsigned char m_pad00[0x4];
    CCreatureActor* m_pActor;
    unsigned char m_pad08[0xc];
    float m_fMoveSpeed;

    void TriggerMovementAnim(int nMoveDir);
};

void CMovementAnimDriver::TriggerMovementAnim(int nMoveDir) {
    if (m_pActor == NULL) {
        return;
    }
    SAnimPlayParams params;
    params.m_nPriority = 0;
    params.m_nCategory = 0xb;
    m_pActor->SetAnimFlag(0x1b, 0, -1, 2.0f);
    switch (nMoveDir) {
        case -2:
            m_pActor->SetAnimFlag(0x1b, 1, 1, 2.0f);
            params.m_nAnimId = 0x59;
            break;
        case -1:
            m_pActor->SetAnimFlag(0x1b, 1, 1, 2.0f);
            if (m_fMoveSpeed < 4.5f) {
                params.m_nAnimId = 0x57;
            } else {
                params.m_nAnimId = 0xb7;
            }
            break;
        case -3:
            m_pActor->SetAnimFlag(0x1b, 1, 0, 2.0f);
            params.m_nAnimId = 0x5b;
            break;
        case -4:
            m_pActor->SetAnimFlag(0x1b, 1, 0, 2.0f);
            params.m_nAnimId = 0x5a;
            break;
    }
    m_pActor->m_pAnimPlayback->QueueAnimEvent(&params, 0);
}
