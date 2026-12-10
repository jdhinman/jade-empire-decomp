// Function: je_render_00633400
// Address:  0x00633400 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:30:14.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633400
/*
 * Notes:
 * Role & Subsystem:
 * CAurImpactEffect::SpawnImpact initializes and spawns an impact visual effect in the Aurora Engine D3D9 renderer (Aurora_Renderer_D3D9). After invoking base initialization, it configures the effect's CAurPart render stage, effect parameters, "impact" animation playback, world position, and axis-angle-rotated orientation quaternion.
 * 
 * Parameters & Key Struct Layout:
 * - this (CAurImpactEffect*, ecx): Effect instance storing CVector3 m_vPosition (+0x08), float m_fSpinAngle (+0x20), CQuaternion m_qOrientation (+0x34, w/x/y/z), CVector3 m_vSpinAxis (+0x44), and CAurPart* m_pPart (+0x70).
 * - nArg1, nArg2 (int): Forwarded with scale 1.0f to InitBase(nArg1, nArg2, 1.0f).
 * - nParam (int): Passed to CAurPart::SetEffectParam(nParam, 1) (+0x148).
 * - Global g_nDefaultImpactStage (int): Render stage index passed with priority 3 to SetRenderStage (+0x8c).
 * 
 * Algorithm & Side Effects:
 * 1. Calls InitBase(nArg1, nArg2, 1.0f).
 * 2. If m_pPart is non-null:
 *    - Sets render stage (g_nDefaultImpactStage, 3), effect param (nParam, 1), and starts "impact" animation (speed 1.0f, loop 1, start 0.0f, duration -1.0f, flags 0).
 *    - Applies position via SetPosition(m_vPosition).
 *    - Constructs CQuaternion(m_vSpinAxis, m_fSpinAngle), computes Hamilton product m_qOrientation * qSpin, and applies it via SetOrientation.
 * 
 * Compiler Codegen Details:
 * Force-inlining CQuaternion::operator* with the exact component operand order and passing m_qOrientation * CQuaternion(m_vSpinAxis, m_fSpinAngle) directly to SetOrientation preserves all three 16-byte stack temporaries (sub esp, 0x30) and reproduces all 53 x87 instructions and 130 total instructions under MSVC 7.1 (/O2) with stack_delta == 0.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(CVector3 vAxis, float fAngle);

    __forceinline CQuaternion operator*(const CQuaternion& rhs) const {
        CQuaternion res;
        res.w = rhs.w * w - x * rhs.x - y * rhs.y - z * rhs.z;
        res.x = rhs.x * w + z * rhs.y + x * rhs.w - y * rhs.z;
        res.y = y * rhs.w - z * rhs.x + rhs.y * w + x * rhs.z;
        res.z = y * rhs.x + z * rhs.w - x * rhs.y + rhs.z * w;
        return res;
    }
};

extern int g_nDefaultImpactStage;

class CAurPart {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int bLoop, float fStart, float fDuration, int nFlags);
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
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void SetRenderStage(int nStage, int nPriority);
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual CVector3 SetPosition(CVector3 vPos);
    virtual CQuaternion SetOrientation(CQuaternion qOri);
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
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void V114();
    virtual void V118();
    virtual void V11C();
    virtual void V120();
    virtual void V124();
    virtual void V128();
    virtual void V12C();
    virtual void V130();
    virtual void V134();
    virtual void V138();
    virtual void V13C();
    virtual void V140();
    virtual void V144();
    virtual void SetEffectParam(int nParam, int bEnable);
};

class CAurImpactEffect {
public:
    int m_nPad0[2];
    CVector3 m_vPosition;
    int m_nPad14[3];
    float m_fSpinAngle;
    int m_nPad24[4];
    CQuaternion m_qOrientation;
    CVector3 m_vSpinAxis;
    int m_nPad50[8];
    CAurPart* m_pPart;

    void InitBase(int nArg1, int nArg2, float fScale);
    void SpawnImpact(int nArg1, int nArg2, int nParam);
};

void CAurImpactEffect::SpawnImpact(int nArg1, int nArg2, int nParam) {
    InitBase(nArg1, nArg2, 1.0f);
    if (m_pPart != 0) {
        m_pPart->SetRenderStage(g_nDefaultImpactStage, 3);
        m_pPart->SetEffectParam(nParam, 1);
        m_pPart->PlayAnimation("impact", 1.0f, 1, 0.0f, -1.0f, 0);
        m_pPart->SetPosition(m_vPosition);
        m_pPart->SetOrientation(m_qOrientation * CQuaternion(m_vSpinAxis, m_fSpinAngle));
    }
}
