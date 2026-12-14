// Function: je_game_004d4650
// Address:  0x004d4650 (478 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:34:40.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d4650
/*
 * Notes:
 * CAmbientAgent::UpdateVisuals synchronizes an ambient creature/boid agent's 3D visual model orientation, world position, walkmesh ground height, and active animation state.
 * 
 * Parameters and key fields:
 * - pConfig: CAmbientConfig* containing animation IDs m_nAnim2 (+0xa8), m_nAnim3 (+0xac), m_nAnim4 (+0xb0), and m_nMoveAnim (+0xb4).
 * - bSkipGroundSnap: non-zero to disable periodic walkmesh height snapping (e.g., for airborne agents).
 * - this+0x00 (m_vPosition), +0x18 (m_vVelocity), +0x3c (m_vOrientation): 3D spatial vectors.
 * - this+0x48 (m_nAnimMode), +0x49 (m_nState), +0x50 (m_bInFlight), +0x58 (m_nCurrentAnim), +0x5c (m_pGoal), +0x60 (m_fDistAccum), +0x64 (m_pModel).
 * 
 * Algorithm and side effects:
 * 1. Initializes default animation ID to 8 and computes scalar velocity via VectorLength(&m_vVelocity); returns immediately if m_pModel is null.
 * 2. Chooses the desired animation ID from m_nState: state 3 copies m_pGoal->m_nSubState (+0x18) into m_nAnimMode and switches on 2/3/4 for config anims; state 6 selects 8; other states set m_nAnimMode = 5 and choose 4 (if m_bInFlight) or max(0, pConfig->m_nMoveAnim). If fSpeed > 0.005f, overrides the animation with the flight/move animation.
 * 3. Updates m_pModel->SetOrientation(m_vOrientation), accumulates squared displacement from m_pModel->GetPosition() into m_fDistAccum, and if !bSkipGroundSnap && m_fDistAccum > 0.0025, snaps m_vPosition.z to the area walkmesh height and resets m_fDistAccum to 0.
 * 4. Calls m_pModel->SetPosition(m_vPosition, 1). If m_nState == 6 and both current and target animations lie in [8, 12], returns without interrupting; otherwise, if m_pModel->IsReady(0xff) and nAnim != m_nCurrentAnim, triggers PlayAnimation(nAnim, 1.0f, 0, 0) and records m_nCurrentAnim.
 * 
 * Compiler codegen notes:
 * Caching g_pGameApp->m_pAreaManager in a local pointer before FindWalkmesh forces ecx to be loaded prior to the 12-byte CVector3 by-value stack copy, matching the exact register allocation and 0x18-byte local frame.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-(const CVector3& rhs) const {
        return CVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CAmbientGoal {
    unsigned char m_pad00[0x18];
    unsigned char m_nSubState;
};

struct CAmbientConfig {
    unsigned char m_pad00[0xa8];
    int m_nAnim2;
    int m_nAnim3;
    int m_nAnim4;
    int m_nMoveAnim;
};

struct CAmbientModel {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08();
    virtual int IsReady(int nMask);                                    // +0x0c
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void PlayAnimation(int nAnim, float fSpeed, int a, int b); // +0x30
    virtual void Pad34();
    virtual void SetOrientation(CVector3 vOri);                        // +0x38
    virtual void SetPosition(CVector3 vPos, int bUpdate);              // +0x3c
    virtual void Pad40();
    virtual CVector3 GetPosition();                                    // +0x44
};

struct CWalkmeshQuery {
    float GetHeight();
};

struct CAreaManager {
    CWalkmeshQuery* FindWalkmesh(CVector3 vPos, int bFlag1, int bFlag2);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CAreaManager* m_pAreaManager;
};

extern CGameApp* g_pGameApp;

extern "C" {
    float __cdecl VectorLength(const CVector3* pVec);
    float __cdecl VectorLengthSq(const CVector3* pVec);
}

struct CAmbientAgent {
    CVector3 m_vPosition;           // +0x00
    unsigned char m_pad0c[0xc];
    CVector3 m_vVelocity;           // +0x18
    unsigned char m_pad24[0x18];
    CVector3 m_vOrientation;        // +0x3c
    unsigned char m_nAnimMode;      // +0x48
    unsigned char m_nState;         // +0x49
    unsigned char m_pad4a[0x6];
    int m_bInFlight;                // +0x50
    unsigned char m_pad54[0x4];
    int m_nCurrentAnim;             // +0x58
    CAmbientGoal* m_pGoal;          // +0x5c
    float m_fDistAccum;             // +0x60
    CAmbientModel* m_pModel;        // +0x64

    void UpdateVisuals(CAmbientConfig* pConfig, int bSkipGroundSnap);
};

void CAmbientAgent::UpdateVisuals(CAmbientConfig* pConfig, int bSkipGroundSnap) {
    int nAnim = 8;
    float fSpeed = VectorLength(&m_vVelocity);

    if (m_pModel == 0) {
        return;
    }

    if (m_nState == 3) {
        m_nAnimMode = m_pGoal->m_nSubState;
        switch (m_nAnimMode) {
        case 2:
            nAnim = pConfig->m_nAnim2;
            break;
        case 3:
            nAnim = pConfig->m_nAnim3;
            break;
        case 4:
            nAnim = pConfig->m_nAnim4;
            break;
        }
    } else if (m_nState == 6) {
        nAnim = 8;
    } else {
        if (m_bInFlight != 0) {
            nAnim = 4;
        } else {
            nAnim = pConfig->m_nMoveAnim;
            if (nAnim < 0) {
                nAnim = 0;
            }
        }
        m_nAnimMode = 5;
    }

    if (fSpeed > 0.005f) {
        if (m_bInFlight != 0) {
            nAnim = 4;
        } else {
            nAnim = pConfig->m_nMoveAnim;
            if (nAnim < 0) {
                nAnim = 0;
            }
        }
    }

    m_pModel->SetOrientation(m_vOrientation);

    CVector3 vDiff = m_vPosition - m_pModel->GetPosition();
    m_fDistAccum += VectorLengthSq(&vDiff);

    if (bSkipGroundSnap == 0 && m_fDistAccum > 0.0025) {
        CAreaManager* pAreaMgr = g_pGameApp->m_pAreaManager;
        m_vPosition.z = pAreaMgr->FindWalkmesh(m_vPosition, 1, 0)->GetHeight();
        m_fDistAccum = 0.0f;
    }

    m_pModel->SetPosition(m_vPosition, 1);

    if (m_nState == 6 && m_nCurrentAnim >= 8 && m_nCurrentAnim <= 12 && nAnim >= 8 && nAnim <= 12) {
        return;
    }

    if (m_pModel->IsReady(0xff) != 0 && nAnim != m_nCurrentAnim) {
        m_pModel->PlayAnimation(nAnim, 1.0f, 0, 0);
        m_nCurrentAnim = nAnim;
    }
}
