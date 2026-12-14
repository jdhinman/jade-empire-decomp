// Function: je_game_00421cb0
// Address:  0x00421cb0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:19:04.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00421cb0
/*
 * Notes:
 * CCameraController::UpdatePosition(float fDeltaTime) clamps and updates the controlled game entity's world position whenever both m_pTarget (+0x38) and m_pOwner (+0x3c) are non-null. The fDeltaTime parameter is accepted to satisfy the update callback signature (ret 0x4) but unused in this implementation. When active, it queries the owner entity's current 3D position via virtual GetPosition() at vtable slot 43 (+0xac), passes the resulting 12-byte Vector by value along with flag 1 to ClampPosition(Vector, int), and applies the clamped Vector back to m_pOwner via virtual SetPosition(Vector) at vtable slot 39 (+0x9c), which also returns a Vector by value (discarded). Finally, it calls OnPositionUpdated(0) to notify dependent state. MSVC 7.1 reserves 0x18 bytes on the stack for two 12-byte Vector temporaries, reusing the GetPosition() return buffer slot (+0x14) for the discarded SetPosition() return value while storing vClamped at +0x08.
 */

struct Vector {
    float x;
    float y;
    float z;
};

class CGameEntity {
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
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual Vector SetPosition(Vector vPos);
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual Vector GetPosition();
};

class CCameraController {
public:
    unsigned char m_pad00[0x38];
    void* m_pTarget;
    CGameEntity* m_pOwner;

    Vector ClampPosition(Vector vPos, int bFlag);
    void OnPositionUpdated(int bForce);
    void UpdatePosition(float fDeltaTime);
};

void CCameraController::UpdatePosition(float fDeltaTime) {
    if (m_pTarget != 0 && m_pOwner != 0) {
        Vector vClamped = ClampPosition(m_pOwner->GetPosition(), 1);
        m_pOwner->SetPosition(vClamped);
        OnPositionUpdated(0);
    }
}
