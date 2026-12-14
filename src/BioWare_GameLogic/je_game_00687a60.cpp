// Function: je_game_00687a60
// Address:  0x00687a60 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:51:50.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687a60
/*
 * Notes:
 * CMiniGameScrollingEntity::Update advances a scrolling shooter minigame entity along the vertical scroll axis while respecting the minigame's slow-motion time dilation. Using the __thiscall convention with one float stack parameter fDeltaTime (ret 0x4), it first calls CMiniGameBaseEntity::BaseUpdate(fDeltaTime) to run common entity update logic.
 * 
 * Next, it inspects the global g_pMiniGameState pointer: if m_bSlowMoActive (offset +0x314) is non-zero and this entity's m_nEntityGroup (offset +0x50) equals 1, fDeltaTime is divided by m_fSlowMoDivisor (offset +0x320). Then, if m_nState (offset +0x04) is 1, 2, or 4, it retrieves the entity's current 3D position via m_pNode->GetPosition() (m_pNode at +0x10, virtual vtable +0xAC), adds fDeltaTime * g_pMiniGameState->m_fScrollSpeed * 0.5f (m_fScrollSpeed at +0x434) to vPos.y, and writes the updated position back via m_pNode->SetPosition(vPos) (vtable +0x9C).
 * 
 * Under MSVC 7.1 /O2, both GetPosition() and SetPosition(Vector) return a 12-byte Vector by value via hidden stack output pointers ([esp+0x4] and [esp+0x10]), reserving 0x18 bytes of local stack space and matching all 48 instructions identically.
 */

#define VPAD4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#define VPAD16(p) VPAD4(p##a) VPAD4(p##b) VPAD4(p##c) VPAD4(p##d)

struct Vector {
    float x;
    float y;
    float z;
};

class CMiniGameNode {
public:
    VPAD16(v0) VPAD16(v1)
    VPAD4(v2)
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual Vector SetPosition(Vector vPos);
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual Vector GetPosition();
};

struct CMiniGameState {
    unsigned char m_pad000[0x314];
    unsigned char m_bSlowMoActive;
    unsigned char m_pad315[0xb];
    float m_fSlowMoDivisor;
    unsigned char m_pad324[0x110];
    float m_fScrollSpeed;
};

extern CMiniGameState* g_pMiniGameState;

class CMiniGameBaseEntity {
public:
    void BaseUpdate(float fDeltaTime);
};

class CMiniGameScrollingEntity : public CMiniGameBaseEntity {
public:
    unsigned char m_pad00[0x4];
    int m_nState;
    unsigned char m_pad08[0x8];
    CMiniGameNode* m_pNode;
    unsigned char m_pad14[0x3c];
    int m_nEntityGroup;

    void Update(float fDeltaTime);
};

void CMiniGameScrollingEntity::Update(float fDeltaTime) {
    BaseUpdate(fDeltaTime);

    if (g_pMiniGameState->m_bSlowMoActive && m_nEntityGroup == 1) {
        fDeltaTime /= g_pMiniGameState->m_fSlowMoDivisor;
    }

    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        Vector vPos = m_pNode->GetPosition();
        vPos.y += fDeltaTime * g_pMiniGameState->m_fScrollSpeed * 0.5f;
        m_pNode->SetPosition(vPos);
    }
}
