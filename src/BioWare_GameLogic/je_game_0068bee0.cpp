// Function: je_game_0068bee0
// Address:  0x0068bee0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:53:51.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068bee0
/*
 * Notes:
 * CShooterActor::ResetActorState (VA 0x0068bee0, 55 bytes) resets an animated actor's model playback and internal state fields before re-entering its spawn animation sequence in the Aurora engine minigame/actor logic subsystem.
 * 
 * Calling convention and layout: __thiscall with this in ECX and zero stack arguments. Key actor fields accessed are the Aurora model pointer m_pModel at offset +0x10 (CAurObject*), the primary action state m_nActionState at offset +0x30, and a secondary sub-state counter m_nSubState at offset +0x15c.
 * 
 * Algorithm and side effects:
 * 1. Calls m_pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, 0) via virtual slot 6 (vtable offset +0x18), clearing any currently playing model animation with default speed 1.0f, non-looping, zero blend time, and unbounded duration (-1.0f).
 * 2. Clears m_nSubState (+0x15c) to 0.
 * 3. Invokes CShooterActor::InitSpawnAnimation (VA 0x00685e20), which registers the "donedie" animation callback and starts the "spawn" animation (falling back to "pause" if unavailable).
 * 4. Resets m_nActionState (+0x30) to 0.
 * 
 * Edge cases and codegen: m_pModel is dereferenced unconditionally without a null check, assuming the actor has already been bound to a valid CAurObject. Under MSVC 7.1 /O2, ECX is saved in ESI, the right-to-left stack pushes for the six arguments are interleaved with loading [esi+0x10] and its vtable pointer into ECX/EAX, and the store to [esi+0x15c] is scheduled between restoring ECX=ESI and the direct call to InitSpawnAnimation.
 */

class CAurObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int PlayAnimation(const char* sAnimName, float fSpeed, int bLoop, float fBlendTime, float fDuration, int nFlags);
};

class CShooterActor {
public:
    unsigned char m_pad000[0x10];
    CAurObject* m_pModel;            // +0x10
    unsigned char m_pad014[0x1c];
    int m_nActionState;              // +0x30
    unsigned char m_pad034[0x128];
    int m_nSubState;                 // +0x15c

    void InitSpawnAnimation();
    void ResetActorState();
};

void CShooterActor::ResetActorState() {
    m_pModel->PlayAnimation(0, 1.0f, 0, 0.0f, -1.0f, 0);
    m_nSubState = 0;
    InitSpawnAnimation();
    m_nActionState = 0;
}
