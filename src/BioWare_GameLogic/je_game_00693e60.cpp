// Function: je_game_00693e60
// Address:  0x00693e60 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:21:02.908Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693e60
/*
 * Notes:
 * CScrollMover::Update(float fDeltaTime) advances a game entity along the Y axis during active movement states in the Jade Empire gameplay/mini-game mover subsystem. It first delegates to CMoverBase::Update(fDeltaTime) to run common mover updates. Next, it checks m_nState (+0x04) against the active states 1, 2, or 4. When in one of those states, it queries the entity's current 3D position via m_pEntity->GetPosition() (m_pEntity at +0x10, virtual slot 43 at +0xac, returning a 12-byte Vector by value), increments vPos.y by fDeltaTime * g_pGameSettings->m_fScrollSpeed * 0.5f (reading m_fScrollSpeed at offset +0x434 of the global settings singleton), and writes the updated position back via m_pEntity->SetPosition(vPos) (virtual slot 39 at +0x9c, also returning a discarded Vector by value). MSVC 7.1 reserves 0x18 bytes on the stack for the two 12-byte Vector return buffers and interleaves the x87 fmul/fadd/fstp sequence with the by-value Vector copy onto the stack.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct CGameSettings {
    unsigned char m_pad00[0x434];
    float m_fScrollSpeed;
};

extern CGameSettings* g_pGameSettings;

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

class CMoverBase {
public:
    void Update(float fDeltaTime);
};

class CScrollMover : public CMoverBase {
public:
    unsigned char m_pad00[0x04];
    int m_nState;
    unsigned char m_pad08[0x08];
    CGameEntity* m_pEntity;

    void Update(float fDeltaTime);
};

void CScrollMover::Update(float fDeltaTime) {
    CMoverBase::Update(fDeltaTime);
    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        Vector vPos = m_pEntity->GetPosition();
        vPos.y += fDeltaTime * g_pGameSettings->m_fScrollSpeed * 0.5f;
        m_pEntity->SetPosition(vPos);
    }
}
