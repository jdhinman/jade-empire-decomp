// Function: je_render_00417420
// Address:  0x00417420 (503 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:50.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417420
/*
 * Notes:
 * Activates the combat camera mode (CCombatCamera::Activate), resetting transition timers, target offsets, and camera FOV, and snapshots the current alpha of every creature in the active area so combat camera occlusion fading can restore them later.
 * 
 * Class & Fields (CCombatCamera):
 * - +0x60 m_fZoomRate, +0x64 m_nField64, +0x78 m_bActive (set to 1), +0x80 m_fTransitionTime (set to 0.35f).
 * - +0x88 m_vLastPos (initialized to FLT_MAX), +0x98..+0xA0 current yaw/pitch/distance copied to +0xA8..+0xB0 saved values, +0xA4 m_fPitch, +0xB4 m_fSavedZoomRate.
 * - +0xC4 m_pStateData (CCameraStateData* with m_nState at +0x0C cleared to 0).
 * - +0xE8 m_vTargetOffset (zeroed), +0xFC m_fBaseFOV (read from g_pAppManager->m_pWorld->m_pCameraMgr->GetFOV at vtable+0x58).
 * 
 * Algorithm & Side Effects:
 * - Clears m_pStateData->m_nState, sets m_bActive = 1 and m_fTransitionTime = 0.35f, and calls InitCamera(1) (0x004140e0).
 * - Snapshots current yaw/pitch/distance; if !bKeepAngles, calls ResetAngles(2, 1, 0) (0x00414fd0) and when m_fPitch < 0.0f forces m_fZoomRate = -fabs(m_fZoomRate) and saves it to m_fSavedZoomRate.
 * - Resets m_vTargetOffset to (0,0,0), m_vLastPos to (FLT_MAX, FLT_MAX, FLT_MAX), zeroes auxiliary state fields, and queries current FOV.
 * - Extracts the current area's object table index from pWorld->GetCurrentArea()->m_nObjectId (+0x08) using the local/global bitmasks (0x006e8350..0x006e836c), iterates all creatures (type 9) via GetFirstObjectInArea (0x00461200) / GetNextObjectInArea (0x00460410), and stores each creature's sub-model 0xFF alpha (vtable+0x118) into CCreature::m_fSavedAlpha (+0x59C).
 * - Clears m_nField64 = 0 before returning.
 * 
 * Compiler Codegen Notes:
 * - Copying yaw/pitch/distance as three separate float fields instead of a Vector struct reproduces the exact scalar mov sequence and aligns the scratch register phase (edx/ecx/eax) across the Vector(0) and Vector(FLT_MAX) assignments.
 */

#include <math.h>
#include <float.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct CSubModel {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69();
    virtual float GetAlpha(); // +0x118
};

struct CModelGroup {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CSubModel* GetSubModel(int nSlot); // +0x0C
};

struct CCreature {
    unsigned char m_pad00[0x234];
    CModelGroup m_ModelGroup; // +0x234
    unsigned char m_pad238[0x364];
    float m_fSavedAlpha;      // +0x59C
};

struct CGameObject {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14();
    virtual CCreature* AsCreature(); // +0x3C
};

struct CArea {
    unsigned char m_pad00[0x08];
    unsigned int m_nObjectId;
};

struct CCameraManager {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21();
    virtual float GetFOV(); // +0x58
};

struct CWorld {
    unsigned char m_pad00[0x124];
    CCameraManager* m_pCameraMgr;

    CArea* GetCurrentArea();
    CGameObject* GetFirstObjectInArea(unsigned int nAreaIdx, int nObjType, int* pIter);
    CGameObject* GetNextObjectInArea(unsigned int nAreaIdx, int nObjType, int* pIter);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;
extern unsigned int g_nLocalFlagMask;
extern unsigned int g_nLocalIdMask;
extern unsigned int g_nLocalIdShift;
extern unsigned int g_nGlobalIdMask;
extern unsigned int g_nGlobalIdShift;

struct CCameraStateData {
    unsigned char m_pad00[0x0C];
    int m_nState;
};

class CCombatCamera {
public:
    unsigned char m_pad00[0x60];
    float m_fZoomRate;            // +0x60
    int m_nField64;               // +0x64
    unsigned char m_pad68[0x10];
    int m_bActive;                // +0x78
    unsigned char m_pad7C[0x04];
    float m_fTransitionTime;      // +0x80
    int m_nField84;               // +0x84
    Vector m_vLastPos;            // +0x88
    int m_nField94;               // +0x94
    float m_fCurrentYaw;          // +0x98
    float m_fCurrentPitch;        // +0x9C
    float m_fCurrentDist;         // +0xA0
    float m_fPitch;               // +0xA4
    float m_fSavedYaw;            // +0xA8
    float m_fSavedPitch;          // +0xAC
    float m_fSavedDist;           // +0xB0
    float m_fSavedZoomRate;       // +0xB4
    unsigned char m_padB8[0x0C];
    CCameraStateData* m_pStateData; // +0xC4
    unsigned char m_padC8[0x18];
    int m_nFieldE0;               // +0xE0
    int m_nFieldE4;               // +0xE4
    Vector m_vTargetOffset;       // +0xE8
    int m_nFieldF4;               // +0xF4
    int m_nFieldF8;               // +0xF8
    float m_fBaseFOV;             // +0xFC
    int m_nField100;              // +0x100
    int m_nField104;              // +0x104

    void InitCamera(int bFlag);
    void ResetAngles(int nMode, int bArg1, int bArg2);
    void Activate(int bKeepAngles);
};

inline unsigned int ExtractObjectIndex(const unsigned int& nObjId) {
    if (nObjId & g_nLocalFlagMask) {
        return (nObjId & g_nLocalIdMask) >> g_nLocalIdShift;
    }
    return (nObjId & g_nGlobalIdMask) >> g_nGlobalIdShift;
}

void CCombatCamera::Activate(int bKeepAngles) {
    m_pStateData->m_nState = 0;
    m_bActive = 1;
    m_fTransitionTime = 0.35f;
    InitCamera(1);

    m_fSavedYaw = m_fCurrentYaw;
    m_fSavedPitch = m_fCurrentPitch;
    m_fSavedDist = m_fCurrentDist;
    if (!bKeepAngles) {
        ResetAngles(2, 1, 0);
        if (m_fPitch < 0.0f) {
            m_fZoomRate = -(float)fabs(m_fZoomRate);
            m_fSavedZoomRate = m_fZoomRate;
        }
    }

    m_vTargetOffset = Vector(0.0f, 0.0f, 0.0f);
    m_vLastPos = Vector(FLT_MAX, FLT_MAX, FLT_MAX);
    m_nField84 = 0;
    m_nField94 = 0;
    m_nFieldE0 = 0;
    m_nFieldE4 = 0;
    m_nFieldF4 = 0;
    m_nFieldF8 = 0;
    m_fBaseFOV = g_pAppManager->m_pWorld->m_pCameraMgr->GetFOV();
    m_nField100 = 0;
    m_nField104 = 0;

    int nIter = 0;
    CWorld* pWorld = g_pAppManager->m_pWorld;
    unsigned int nAreaIdx = ExtractObjectIndex(pWorld->GetCurrentArea()->m_nObjectId);
    for (CGameObject* pObj = pWorld->GetFirstObjectInArea(nAreaIdx, 9, &nIter);
         pObj != 0;
         pObj = pWorld->GetNextObjectInArea(nAreaIdx, 9, &nIter))
    {
        CCreature* pCreature = pObj->AsCreature();
        if (pCreature->m_ModelGroup.GetSubModel(0xFF)) {
            pCreature->m_fSavedAlpha = pCreature->m_ModelGroup.GetSubModel(0xFF)->GetAlpha();
        }
    }

    m_nField64 = 0;
}
