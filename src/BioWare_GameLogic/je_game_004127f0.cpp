// Function: je_game_004127f0
// Address:  0x004127f0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:07:59.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004127f0
/*
 * Notes:
 * Function: CCameraController::ClampCameraHeight(Vector vPos)
 * Subsystem: Gameplay / Camera Ground-Height Clamping
 * 
 * Role: Clamps a candidate camera Z height against the walkmesh ground elevation beneath the camera's active target object (falling back from m_pPrimaryTarget to m_pSecondaryTarget), snapping up to ground level when below fHeight - 1.0f and capping at fHeight + m_fMaxHeightOffset.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CCameraController:
 *   - +0x40: CGameObject* m_pPrimaryTarget.
 *   - +0x44: CGameObject* m_pSecondaryTarget.
 *   - +0x54: float m_fMaxHeightOffset.
 * - vPos (Vector, passed by value, 12 bytes): Candidate camera position; only vPos.z is read.
 * - CGameObject: virtual GetPositionalData() at vtable +0x74 returning CPositionalData* (Vector m_vPosition at +0x04); asserts cgameobject.h line 0xe3 if NULL.
 * - Global g_pGameApp (0x0076c924) -> +0xa0 (CClientExoApp*) -> GetCurrentArea() (0x004246d0) -> GetGroundHeight(Vector, int, int) (0x00410080).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes fHeight = vPos.z and fResult = vPos.z.
 * 2. Selects pTarget = m_pPrimaryTarget ? m_pPrimaryTarget : m_pSecondaryTarget.
 * 3. If pTarget is non-NULL, fetches its position via GetPosition() and queries area walkmesh height with flags (1, 0) into fHeight.
 * 4. If fHeight != -9.0f (valid walkmesh sentinel): sets fResult = fHeight if vPos.z < fHeight - 1.0f, else sets fResult = fHeight + m_fMaxHeightOffset if vPos.z > fHeight + m_fMaxHeightOffset.
 * 5. Returns fResult.
 * 
 * Compiler Notes:
 * Assigning fResult across the clamping branches creates the 4-byte spill slot [esp+8], caching pClient hoists ecx = g_pGameApp->m_pClientApp ahead of the stack Vector copy, and returning CPositionalData::GetPosition() via an inline getter keeps add eax, 4 before mov esi, [eax].
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CPositionalData {
    unsigned char m_pad00[0x4];
    Vector m_vPosition;
    const Vector& GetPosition() const { return m_vPosition; }
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CPositionalData* GetPositionalData();

    const Vector& GetPosition() {
        if (!GetPositionalData()) {
            g_pExoBase->m_pExoDebug->Assert(0xe3, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionalData()->GetPosition();
    }
};

struct CAreaWalkmesh {
    float GetGroundHeight(Vector vPos, int bFlagA, int bFlagB);
};

struct CClientExoApp {
    CAreaWalkmesh* GetCurrentArea();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
};

extern CGameApp* g_pGameApp;

class CCameraController {
public:
    unsigned char m_pad00[0x40];
    CGameObject* m_pPrimaryTarget;
    CGameObject* m_pSecondaryTarget;
    unsigned char m_pad48[0xc];
    float m_fMaxHeightOffset;

    float ClampCameraHeight(Vector vPos);
};

float CCameraController::ClampCameraHeight(Vector vPos) {
    float fHeight = vPos.z;
    float fResult = vPos.z;

    CGameObject* pTarget = m_pPrimaryTarget;
    if (!pTarget) {
        pTarget = m_pSecondaryTarget;
    }

    if (pTarget) {
        const Vector& vTargetPos = pTarget->GetPosition();
        CClientExoApp* pClient = g_pGameApp->m_pClientApp;
        fHeight = pClient->GetCurrentArea()->GetGroundHeight(vTargetPos, 1, 0);
    }

    if (fHeight != -9.0f) {
        if (vPos.z < fHeight - 1.0f) {
            fResult = fHeight;
        } else if (vPos.z > fHeight + m_fMaxHeightOffset) {
            fResult = fHeight + m_fMaxHeightOffset;
        }
    }

    return fResult;
}
