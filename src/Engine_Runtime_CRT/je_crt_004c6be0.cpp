// Function: je_crt_004c6be0
// Address:  0x004c6be0 (483 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:50:05.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c6be0
/*
 * Notes:
 * Attempts to move a creature (CCreature) to *pTargetPos, checking surface hazard triggers for NPCs, walkmesh bypass flags, movement legality, and updating both the position controller and visual model instance.
 * 
 * Parameters & Fields (CCreature):
 * - pTargetPos (const Vector*): destination 3D position.
 * - bUseParam (int): non-zero to pass GetMoveParam() (0x004d8180) to SetPositionWithParam (0x004e27d0) instead of plain SetPosition (0x004e2780).
 * - vtable+0x28: virtual int IsPlayer().
 * - +0x40 m_PositionCtrl: CPositionController embedded subobject.
 * - +0x44 m_vPosition: Vector current world position.
 * - +0x520 m_pModel: CModelInstance* (SetPosition at vtable+0x3C taking Vector and bImmediate flag).
 * - +0x678 m_StateFlags: CStateFlagSet queried via HasFlag (0x0058b910).
 * 
 * Algorithm & Side Effects:
 * - Non-player surface trigger: if !IsPlayer(), (HasFlag(7) || HasFlag(0x18)), and !HasFlag(0x29), queries the current area's room at &m_vPosition via FindRoom (0x0040f550). If the room's walkmesh surface (+0x34) reports material 0x16 at *pTargetPos (0x00469690), creates effect (0x14, 2) via CWorld::CreateEffect (0x00424c30), applies it via ApplyEffect (0x004c4eb0), and returns 1.
 * - Flag 0x29 (unrestricted/teleport move): updates m_PositionCtrl.SetPosition(pTargetPos); if m_pModel is non-null, calls m_pModel->SetPosition(m_vPosition, 1) and returns 1.
 * - Standard validated move: checks CanMoveTo(m_vPosition, *pTargetPos, 0) (0x004c0750) and (!HasFlag(1) || HasFlag(7)), updates m_PositionCtrl, and if m_pModel is non-null calls m_pModel->SetPosition(m_vPosition, 0) and returns 1.
 * 
 * Compiler Codegen Notes:
 * - Caching CWorld* pWorld before chaining pWorld->GetCurrentArea()->FindRoom(&m_vPosition, 0, 0) preserves the exact ecx/edx load order and reuses eax=0 from HasFlag(0x29) for the two zero arguments.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CStateFlagSet {
    int HasFlag(int nFlag);
};

struct CWalkmeshSurface {
    int GetMaterialAt(Vector vPos);
};

struct CAreaRoom {
    unsigned char m_pad00[0x34];
    CWalkmeshSurface* m_pSurface;
};

struct CArea {
    CAreaRoom* FindRoom(const Vector* pPos, int nArg1, int nArg2);
};

struct CWorld {
    CArea* GetCurrentArea();
    void* CreateEffect(int nEffectType, int nSubType);
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CWorld* m_pWorld;
};

extern CAppManager* g_pAppManager;

struct CPositionController {
    void SetPosition(const Vector* pPos);
    void SetPositionWithParam(const Vector* pPos, int nParam);
};

struct CModelInstance {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void SetPosition(Vector vPos, int bImmediate); // +0x3C
};

class CCreature {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual int IsPlayer();                  // +0x28

    unsigned char m_pad04[0x3C];
    CPositionController m_PositionCtrl;      // +0x40
    unsigned char m_pad41[0x03];
    Vector m_vPosition;                      // +0x44
    unsigned char m_pad50[0x4D0];
    CModelInstance* m_pModel;                // +0x520
    unsigned char m_pad524[0x154];
    CStateFlagSet m_StateFlags;              // +0x678

    void ApplyEffect(void* pEffect, int nArg1, int nArg2);
    int CanMoveTo(Vector vFrom, Vector vTo, int bFlag);
    int GetMoveParam();
    int TryMoveToPosition(const Vector* pTargetPos, int bUseParam);
};

int CCreature::TryMoveToPosition(const Vector* pTargetPos, int bUseParam) {
    int bMoved = 0;

    if (!IsPlayer()) {
        if ((m_StateFlags.HasFlag(7) || m_StateFlags.HasFlag(0x18)) && !m_StateFlags.HasFlag(0x29)) {
            CWorld* pWorld = g_pAppManager->m_pWorld;
            CAreaRoom* pRoom = pWorld->GetCurrentArea()->FindRoom(&m_vPosition, 0, 0);
            if (pRoom) {
                CWalkmeshSurface* pSurface = pRoom->m_pSurface;
                if (pSurface->GetMaterialAt(*pTargetPos) == 0x16) {
                    void* pEffect = g_pAppManager->m_pWorld->CreateEffect(0x14, 2);
                    ApplyEffect(pEffect, 0, 0);
                    return 1;
                }
            }
        }
    }

    if (m_StateFlags.HasFlag(0x29)) {
        m_PositionCtrl.SetPosition(pTargetPos);
        if (m_pModel) {
            m_pModel->SetPosition(m_vPosition, 1);
            bMoved = 1;
        }
    } else if (CanMoveTo(m_vPosition, *pTargetPos, 0)) {
        if (!m_StateFlags.HasFlag(1) || m_StateFlags.HasFlag(7)) {
            if (bUseParam) {
                m_PositionCtrl.SetPositionWithParam(pTargetPos, GetMoveParam());
            } else {
                m_PositionCtrl.SetPosition(pTargetPos);
            }
            if (m_pModel) {
                m_pModel->SetPosition(m_vPosition, 0);
                bMoved = 1;
            }
        }
    }

    return bMoved;
}
