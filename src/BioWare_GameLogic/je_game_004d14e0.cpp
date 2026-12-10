// Function: je_game_004d14e0
// Address:  0x004d14e0 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:59:50.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d14e0
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::RunActionFacePoint executes a single tick of the AI "face target point" action in BioWare's game logic layer (BioWare_GameLogic / CGameObject AI actions). It rotates the object toward a 2D target coordinate and monitors completion of the turn animation.
 * 
 * Parameters & Key Struct Layout:
 * - this (CGameObject*, ecx): Game object with virtual GetPositionData() (+0x74), virtual GetAnimController() (+0xcc), and m_wActiveAnim (+0x770, unsigned short).
 * - pAction (SActionNode*): Action queue node holding m_fTargetX (+0x34), m_fTargetY (+0x38), and m_bStartTurn (+0x40).
 * - Globals: g_nActionInProgress (1), g_nActionComplete (2), g_nActionFailed (3).
 * 
 * Algorithm & Side Effects:
 * 1. Fails immediately (returns g_nActionFailed) if HasStateFlag(9) or HasStateFlag(8) is set.
 * 2. Reads the object's current position via inline GetPosition() (which asserts GetPositionData() != 0 at cgameobject.h:227) and computes 2D delta CVector(fTargetX - vPos.x, fTargetY - vPos.y, 0.0f).
 * 3. If !(VectorLengthSquared(vDelta) < 0.0001f):
 *    - When bStartTurn != 0, calls BeginTurnToward(VectorNormalize(vDelta), 0, 0, 15.0f); if that returns 0, stops animation channel 255 via GetAnimController()->GetChannel(255)->StopChannel(). Clears pAction->m_bStartTurn = 0 and returns g_nActionInProgress.
 *    - Otherwise, if HasStateFlag(44) is set, stops channel 255 when m_wActiveAnim != 0xffff and returns g_nActionInProgress.
 * 4. Returns g_nActionComplete once facing or within epsilon.
 * 
 * Compiler Codegen Details:
 * Returning const CVector& from inline GetPosition() reproduces the inlined null-check assert and add eax, 4 member load. Separating HasStateFlag(9) and HasStateFlag(8) keeps the failure epilogue inline, passing VectorNormalize(vDelta) directly by value matches the sub esp, 0xc copy into BeginTurnToward, and !(lenSq < 0.0001f) emits fcomp / fnstsw ax / test ah, 0x5 / jnp across all 125 instructions.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;
extern int g_nActionInProgress;
extern int g_nActionComplete;
extern int g_nActionFailed;

class CVector {
public:
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

float __cdecl VectorLengthSquared(const CVector& v);
CVector __cdecl VectorNormalize(const CVector& v);

class CPositionData {
public:
    int m_nPad0;
    CVector m_vPosition;
};

class CAnimChannel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void StopChannel();
};

class CAnimController {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAnimChannel* GetChannel(int nChannel);
};

struct SActionNode {
    int m_nPad0[13];
    float m_fTargetX;
    float m_fTargetY;
    int m_nPad3C;
    int m_bStartTurn;
};

class CGameObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual CPositionData* GetPositionData();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CAnimController* GetAnimController();

    int m_nPad4[475];
    unsigned short m_wActiveAnim;

    const CVector& GetPosition() {
        if (GetPositionData() == 0) {
            g_pExoBase->m_pErrorHandler->AssertFailed(227, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have positional data");
        }
        return GetPositionData()->m_vPosition;
    }

    int HasStateFlag(int nFlag);
    int BeginTurnToward(CVector vDir, int nArg2, int nArg3, float fSpeed);
    int RunActionFacePoint(SActionNode* pAction);
};

int CGameObject::RunActionFacePoint(SActionNode* pAction) {
    if (HasStateFlag(9)) {
        return g_nActionFailed;
    }
    if (HasStateFlag(8)) {
        return g_nActionFailed;
    }
    float fTargetX = pAction->m_fTargetX;
    float fTargetY = pAction->m_fTargetY;
    int bStartTurn = pAction->m_bStartTurn;
    const CVector& vPos = GetPosition();
    CVector vDelta(fTargetX - vPos.x, fTargetY - vPos.y, 0.0f);
    if (!(VectorLengthSquared(vDelta) < 0.0001f)) {
        if (bStartTurn != 0) {
            if (!BeginTurnToward(VectorNormalize(vDelta), 0, 0, 15.0f)) {
                GetAnimController()->GetChannel(255)->StopChannel();
            }
            pAction->m_bStartTurn = 0;
            return g_nActionInProgress;
        }
        if (HasStateFlag(44)) {
            if (m_wActiveAnim != 0xffff) {
                GetAnimController()->GetChannel(255)->StopChannel();
            }
            return g_nActionInProgress;
        }
    }
    return g_nActionComplete;
}
