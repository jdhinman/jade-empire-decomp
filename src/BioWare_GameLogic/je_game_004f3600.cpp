// Function: je_game_004f3600
// Address:  0x004f3600 (1320 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:02.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f3600
/*
 * Notes:
 * Purpose: PlayerController::sub_004f3600 (BioWare_GameLogic.cpp, 0x004f3600, 1320 bytes) updates active camera state and dispatches player locomotion inputs each tick. It first queries g_pApp->client->camMgr (+0xa0 -> +0x124) and exits early if this->movement (+0x7ec) is null. When camMgr->GetActiveCamera(-1) (vtable +0x90) is non-null, it copies curCamInput (+0x980) into prevCamInput (+0x988), stores input->fPitch (+0x38) and input->fYaw (+0x54) into curCamInput, and handles camera lock transitions based on lockRequested (+0x994) and camCtrl->subState->isLocked (+0x117c -> +0x20 -> +0x50): acquiring lock-on (mode 0x1073) via client->FindObject(&this->targetId [+0x44], 0, 0)->Resolve()->targetData (+0x19c) when not lockBlocked (+0x58), allowed (allowLock +0x28 in mode 0x1071), unpaused (g_pApp->isPaused +0x40), and blockCounter (+0x1ec) == 0; releasing lock via ResetLock() with dirtyFlag (+0x0d) = 1; or updating modes 0x106e, 0x1071, 0x1073, and 0x1074 using g_pTimer->deltaTime (+0x20) and updating MovementComponent::SetCameraControlFlag. In the movement phase, if movement->isActive (+0x0c) is zero it zeroes both axes via vtable +0x0c/+0x10. Otherwise it distinguishes neutral input (moveX == 0.0f && moveY == 0.0f, resetting moveState +0x848 to 0 after StopMovement if it was 1) from active input (clearing idleResetField +0x1238, handling moveState 0 via StopMovement/CanStartMoveAction/AddAction(0x1c, 0xffff, ...) and zeroing axes on non-0/1 states). For action states 0x1b or 0x28 under controlMode (+0x7c0) 1 or 2, it calls ApplySpecialMove(moveY, -moveX, 0), zeroes axes, and notifies g_pApp->gui (+0xa8) with code 1000 when combatFlag (+0x588) is 0. ABI & codegen: __thiscall member function taking 4 stack args (ret 0x10) with x87 comparisons (fucompp/fnstsw ax/test ah,0x44) and fchs for -moveX. Using local ClientState* pClient = g_pApp->client yields mov eax, ds:<addr>; mov ecx, [eax+0xa0] and lea edx, [esi+0x44] while restoring eax for the vtable call on camMgr. Using an int bSetMove = 1 guard cleared in both special-move branches causes MSVC .NET 2003 (/O2) to emit both special-move blocks independently without tail-merging while sharing the trailing SetMoveX(moveX)/SetMoveY(moveY) epilogue. Edge cases: null movement pointer, null active camera, inactive movement component, locked-camera fallback to 0x106e when subState->isLocked drops, and non-0/1 moveState early zeroing.
 */

#include "je_common.h"

struct InputState {
    uint8_t pad00[0x38];
    float fPitch;
    uint8_t pad3c[0x18];
    float fYaw;
};

struct CameraMode {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual int GetType();

    void UpdateModeA(float moveX, float moveY, InputState* input, float dt);
    void UpdateModeB(float moveX, float moveY, float pitch, float yaw, float dt);
    void UpdateModeC(float moveX, float moveY, float pitch, float yaw, float dt);
};

struct CameraManager {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void vfn50();
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual void vfn60();
    virtual void vfn64();
    virtual void vfn68();
    virtual void vfn6c();
    virtual void vfn70();
    virtual void vfn74();
    virtual void vfn78();
    virtual void vfn7c();
    virtual void vfn80();
    virtual void vfn84();
    virtual void vfn88();
    virtual void vfn8c();
    virtual CameraMode* GetActiveCamera(int index);
};

struct TargetData {
    uint8_t pad00[0x28];
    int32_t allowLock;
};

struct TargetActor {
    uint8_t pad00[0x19c];
    TargetData* targetData;
};

struct TargetHandle {
    TargetActor* Resolve();
};

struct ClientState {
    uint8_t pad00[0x124];
    CameraManager* camMgr;
    uint8_t pad128[0xc4];
    uint32_t blockCounter;

    TargetHandle* FindObject(uint32_t* objId, int arg1, int arg2);
};

struct GuiState {
    void Notify(int code);
};

struct AppState {
    uint8_t pad00[0x40];
    int32_t isPaused;
    uint8_t pad44[0x5c];
    ClientState* client;
    uint8_t pada4[0x4];
    GuiState* gui;
    uint8_t padac[0x714];
    int32_t controlMode;
};

struct TimerState {
    uint8_t pad00[0x20];
    float deltaTime;
};

struct CamSubState {
    uint8_t pad00[0x50];
    int32_t isLocked;

    void ResetLock();
};

struct CamController {
    uint8_t pad00[0x0d];
    uint8_t dirtyFlag;
    uint8_t pad0e[0x12];
    CamSubState* subState;
    uint8_t pad24[0x34];
    int32_t lockBlocked;

    void RequestCameraMode(int mode, TargetData* target);
};

struct MovementComponent {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void SetMoveX(float x);
    virtual void SetMoveY(float y);

    uint8_t pad04[0x08];
    int32_t isActive;

    void SetCameraControlFlag(int flag);
};

extern AppState* g_pApp;
extern TimerState* g_pTimer;

struct PlayerController {
    uint8_t pad00[0x44];
    uint32_t targetId;
    uint8_t pad48[0x540];
    int32_t combatFlag;
    uint8_t pad58c[0x260];
    MovementComponent* movement;
    uint8_t pad7f0[0x58];
    uint8_t moveState;
    uint8_t pad849[0x137];
    Vector2 curCamInput;
    Vector2 prevCamInput;
    uint8_t pad990[0x4];
    int32_t lockRequested;
    uint8_t pad998[0x7e4];
    CamController* camCtrl;
    int32_t modeChangePending;
    uint8_t pad1184[0xb4];
    int32_t idleResetField;

    void StopMovement();
    int HasActionState(int state);
    void ApplySpecialMove(float y, float negX, int flag);
    int CanStartMoveAction();
    void AddAction(int actionId, int groupId,
                   int p1, int p2, int p3, int p4, int p5, int p6,
                   int p7, int p8, int p9, int p10, int p11, int p12,
                   int p13, int p14, int p15, int p16, int p17, int p18,
                   int p19, int p20, int p21, int p22, int p23, int p24);

    void sub_004f3600(float moveX, float moveY, InputState* input, int32_t resetCam);
};

void PlayerController::sub_004f3600(float moveX, float moveY, InputState* input, int32_t resetCam) {

    CameraManager* camMgr = g_pApp->client->camMgr;
    if (!this->movement) {
        return;
    }

    if (camMgr->GetActiveCamera(-1) != 0) {
        
        double pitch = input->fPitch;
        double yaw = input->fYaw;
        this->prevCamInput = this->curCamInput;
        this->curCamInput.x = (float)pitch;
        this->curCamInput.y = (float)yaw;

        camMgr->GetActiveCamera(-1)->GetType();

        if (this->lockRequested && !this->camCtrl->subState->isLocked) {
            ClientState* pClient = g_pApp->client;
            TargetActor* actor = pClient->FindObject(&this->targetId, 0, 0)->Resolve();
            if (actor) {
                TargetData* target = actor->targetData;
                if (target) {
                    int allow = 1;
                    if (camMgr->GetActiveCamera(-1)->GetType() == 0x1071) {
                        allow = target->allowLock;
                    }
                    if (!this->camCtrl->lockBlocked && allow && !g_pApp->isPaused) {
                        if (g_pApp->client->blockCounter <= 0) {
                            this->modeChangePending = 1;
                            this->camCtrl->RequestCameraMode(0x1073, target);
                        }
                    } else {
                        this->lockRequested = 0;
                    }
                }
            }
        } else if (!this->lockRequested && this->camCtrl->subState->isLocked) {
            this->camCtrl->dirtyFlag = 1;
            this->camCtrl->subState->ResetLock();
        } else {
            if (camMgr->GetActiveCamera(-1)->GetType() == 0x106e) {
                CameraMode* cam = camMgr->GetActiveCamera(-1);
                cam->UpdateModeA(moveX, moveY, input, g_pTimer->deltaTime);
                if (resetCam && !this->lockRequested) {
                    this->camCtrl->dirtyFlag = 1;
                    if (g_pApp->client->blockCounter <= 0) {
                        this->modeChangePending = 1;
                        this->camCtrl->RequestCameraMode(0x106e, 0);
                    }
                }
                this->movement->SetCameraControlFlag(1);
            } else if (camMgr->GetActiveCamera(-1)->GetType() == 0x1071) {
                CameraMode* cam = camMgr->GetActiveCamera(-1);
                cam->UpdateModeA(moveX, moveY, input, g_pTimer->deltaTime);
                this->movement->SetCameraControlFlag(1);
            } else if (camMgr->GetActiveCamera(-1)->GetType() == 0x1073) {
                if (this->camCtrl->subState->isLocked) {
                    CameraMode* cam = camMgr->GetActiveCamera(-1);
                    cam->UpdateModeB(moveX, moveY, input->fPitch, input->fYaw, g_pTimer->deltaTime);
                } else {
                    this->modeChangePending = 1;
                    this->camCtrl->RequestCameraMode(0x106e, 0);
                    this->movement->SetCameraControlFlag(1);
                }
            } else if (camMgr->GetActiveCamera(-1)->GetType() == 0x1074) {
                CameraMode* cam = camMgr->GetActiveCamera(-1);
                cam->UpdateModeC(moveX, moveY, input->fPitch, input->fYaw, g_pTimer->deltaTime);
                this->movement->SetCameraControlFlag(0);
            }
        }
    }


    if (this->movement->isActive) {
        int bSetMove = 1;
        if (moveX == 0.0f && moveY == 0.0f) {
            if (this->moveState == 1) {
                this->StopMovement();
            }
            this->moveState = 0;
            if ((this->HasActionState(0x1b) || this->HasActionState(0x28)) &&
                (g_pApp->controlMode == 1 || g_pApp->controlMode == 2)) {
                this->ApplySpecialMove(moveY, -moveX, 0);
                this->movement->SetMoveX(0.0f);
                this->movement->SetMoveY(0.0f);
                if (!this->combatFlag) {
                    g_pApp->gui->Notify(1000);
                }
                bSetMove = 0;
            }
        } else {
            this->idleResetField = 0;
            if (this->moveState != 1) {
                if (this->moveState != 0) {
                    this->movement->SetMoveX(0.0f);
                    this->movement->SetMoveY(0.0f);
                    return;
                }
                this->StopMovement();
                if (this->CanStartMoveAction()) {
                    this->AddAction(0x1c, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    this->movement->SetMoveX(0.0f);
                    this->movement->SetMoveY(0.0f);
                    return;
                }
            }
            if ((this->HasActionState(0x1b) || this->HasActionState(0x28)) &&
                (g_pApp->controlMode == 1 || g_pApp->controlMode == 2)) {
                this->ApplySpecialMove(moveY, -moveX, 0);
                this->movement->SetMoveX(0.0f);
                this->movement->SetMoveY(0.0f);
                if (!this->combatFlag) {
                    g_pApp->gui->Notify(1000);
                }
                bSetMove = 0;
            }
        }
        if (bSetMove) {
            this->movement->SetMoveX(moveX);
            this->movement->SetMoveY(moveY);
        }
    } else {
        this->movement->SetMoveX(0.0f);
        this->movement->SetMoveY(0.0f);
    }
}
