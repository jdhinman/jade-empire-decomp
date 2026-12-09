// Function: je_crt_004ed1e0
// Address:  0x004ed1e0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:04:14.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed1e0
/*
 * Notes:
 * Function: CAnimationStateController::CAnimationStateController(CGameCreature* pCreature)
 * Subsystem: Gameplay / Creature Animation State & Movement Controller
 * 
 * Role: Constructs a CAnimationStateController for an owning CGameCreature, default-initializing two 3D vectors, registering seven animation state IDs, caching the creature model's bounding radius, and resetting internal state flags and counters.
 * 
 * Parameters & Struct Layout:
 * - this (ecx, returned in eax): CAnimationStateController:
 *   - +0x00: void* m_pOwnerData (zeroed).
 *   - +0x0d, +0x0e: unsigned char m_bFlag0D, m_bFlag0E (zeroed).
 *   - +0x2c: int m_nState (zeroed).
 *   - +0x30..+0x3b: Vector m_vStartPos (default-constructed to 0, 0, 0).
 *   - +0x3c..+0x47: Vector m_vEndPos (default-constructed to 0, 0, 0).
 *   - +0x48: float m_fRadius (populated from model vtable +0x118).
 *   - +0x4c: int m_bActive (set to 1).
 *   - +0x50, +0x58, +0x5c: int m_nCounterA, m_nCounterB, m_nCounterC (zeroed).
 * - pCreature (CGameCreature*): Optional owner creature; CVisualProxy* at +0x524 (GetModel() at 0x00450370).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs m_vStartPos and m_vEndPos to zero unconditionally.
 * 2. If pCreature is NULL, returns this immediately.
 * 3. Registers seven animation IDs via RegisterAnimState() (0x004e8d00): 0x1070, 0x106e, 0x106f, 0x1071, 0x1073, 0x1074, 0x1072.
 * 4. Queries pCreature->m_pVisualProxy->GetModel(); if non-NULL, calls GetModel() again and invokes virtual GetBoundingRadius() (vtable +0x118), storing the float into m_fRadius.
 * 5. Resets scalar state fields (m_bActive = 1, others 0) and returns this.
 * 
 * Compiler Notes:
 * MSVC 7.1 caches 0 in ebx and schedules cmp edi, ebx ahead of the six zero-stores from the Vector default constructors, reusing ecx directly for the first RegisterAnimState call.
 */

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CModelInstance {
    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual void VFunc028();
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual float GetBoundingRadius();
};

struct CVisualProxy {
    CModelInstance* GetModel();
};

struct CGameCreature {
    unsigned char m_pad000[0x524];
    CVisualProxy* m_pVisualProxy;
};

class CAnimationStateController {
public:
    void* m_pOwnerData;
    unsigned char m_pad04[0x9];
    unsigned char m_bFlag0D;
    unsigned char m_bFlag0E;
    unsigned char m_pad0F[0x1d];
    int m_nState;
    Vector m_vStartPos;
    Vector m_vEndPos;
    float m_fRadius;
    int m_bActive;
    int m_nCounterA;
    int m_nPad54;
    int m_nCounterB;
    int m_nCounterC;

    void RegisterAnimState(int nAnimId);
    CAnimationStateController(CGameCreature* pCreature);
};

CAnimationStateController::CAnimationStateController(CGameCreature* pCreature) {
    if (pCreature) {
        RegisterAnimState(0x1070);
        RegisterAnimState(0x106e);
        RegisterAnimState(0x106f);
        RegisterAnimState(0x1071);
        RegisterAnimState(0x1073);
        RegisterAnimState(0x1074);
        RegisterAnimState(0x1072);

        if (pCreature->m_pVisualProxy->GetModel()) {
            m_fRadius = pCreature->m_pVisualProxy->GetModel()->GetBoundingRadius();
        }

        m_nState = 0;
        m_bFlag0D = 0;
        m_bFlag0E = 0;
        m_bActive = 1;
        m_pOwnerData = 0;
        m_nCounterA = 0;
        m_nCounterB = 0;
        m_nCounterC = 0;
    }
}
