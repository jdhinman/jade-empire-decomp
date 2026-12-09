// Function: je_game_00685e20
// Address:  0x00685e20 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:22:56.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685e20
/*
 * Notes:
 * Initiates an actor's spawn animation sequence by configuring its model animation slot, registering completion callbacks, and starting either the `"spawn"` animation or a `"pause"` fallback.
 * 
 * Subsystem & Role:
 * Part of the gameplay/actor lifecycle animation subsystem (`CActorSpawnController::BeginSpawnSequence`). Transitions an entity into its active spawned state while wiring animation-event callbacks for spawn completion and death completion.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CActorSpawnController*` containing:
 *   - `+0x04`: `int m_bIsActive` (set to `1`)
 *   - `+0x10`: `ICharacterAnimModel* m_pAnimModel` (virtual slots `+0x18` `PlayAnimation`, `+0x64` `RegisterAnimCallback`, `+0x8c` `SetModelSlotMode`)
 *   - `+0x38`: `int m_nDoneDieCallbackId`
 *   - `+0x3c`: `int m_nDoneSpawnCallbackId`
 *   - `+0xcc`: `int m_nPendingState` (cleared to `0`)
 * - Global `g_nDefaultAnimSlot` (`0x76c908`) passed to `SetModelSlotMode(..., 3)`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_pAnimModel->SetModelSlotMode(g_nDefaultAnimSlot, 3)`.
 * 2. Resets `m_nDoneSpawnCallbackId = 0` and registers `OnAnimDoneDieCallback` (`0x685cd0`) for event `"donedie"` (priority `10.0f`, one-shot `1`), saving the handle in `m_nDoneDieCallbackId`.
 * 3. Attempts `m_pAnimModel->PlayAnimation("spawn", 1.0f, 1, 0, -1.0f, 0)`. If it fails (returns `0`), falls back to `PlayAnimation("pause", 1.0f, 0, 0, -1.0f, 0)`. Otherwise registers `OnAnimDoneSpawnCallback` (`0x685c80`) for `"donespawn"` and stores the handle in `m_nDoneSpawnCallbackId`.
 * 4. Sets `m_nPendingState = 0` and `m_bIsActive = 1`.
 * 
 * Edge Cases & Invariants:
 * - Assumes `m_pAnimModel` is non-NULL when spawning begins.
 * 
 * Compiler Codegen:
 * MSVC 7.1 tail-duplicates the final two member stores (`m_nPendingState = 0; m_bIsActive = 1;`) and `pop esi; ret` into both branches of the `PlayAnimation` check, keeping `this` in `esi`.
 */

extern int g_nDefaultAnimSlot;

typedef void (*AnimEventCallbackFn)(void* pUserData);

void OnAnimDoneDieCallback(void* pUserData);
void OnAnimDoneSpawnCallback(void* pUserData);

struct ICharacterAnimModel {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0;
    virtual int PlayAnimation(const char* szAnimName, float fSpeed, int bLoopOrFlag, int nArg4, float fBlendTime, int nArg6) = 0;
    virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0;
    virtual int RegisterAnimCallback(AnimEventCallbackFn pfnCallback, const char* szEventName, void* pUserData, float fPriority, int bOneShot) = 0;
    virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0;
    virtual void SetModelSlotMode(int nSlotId, int nMode) = 0;
};

class CActorSpawnController {
public:
    unsigned char m_pad00[0x4];
    int m_bIsActive;
    unsigned char m_pad08[0x8];
    ICharacterAnimModel* m_pAnimModel;
    unsigned char m_pad14[0x24];
    int m_nDoneDieCallbackId;
    int m_nDoneSpawnCallbackId;
    unsigned char m_pad40[0x8c];
    int m_nPendingState;

    void BeginSpawnSequence();
};

void CActorSpawnController::BeginSpawnSequence() {
    m_pAnimModel->SetModelSlotMode(g_nDefaultAnimSlot, 3);
    m_nDoneSpawnCallbackId = 0;
    m_nDoneDieCallbackId = m_pAnimModel->RegisterAnimCallback(OnAnimDoneDieCallback, "donedie", this, 10.0f, 1);

    if (!m_pAnimModel->PlayAnimation("spawn", 1.0f, 1, 0, -1.0f, 0)) {
        m_pAnimModel->PlayAnimation("pause", 1.0f, 0, 0, -1.0f, 0);
    } else {
        m_nDoneSpawnCallbackId = m_pAnimModel->RegisterAnimCallback(OnAnimDoneSpawnCallback, "donespawn", this, 10.0f, 1);
    }

    m_nPendingState = 0;
    m_bIsActive = 1;
}
