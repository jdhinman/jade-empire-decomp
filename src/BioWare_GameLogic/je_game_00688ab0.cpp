// Function: je_game_00688ab0
// Address:  0x00688ab0 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:31:53.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688ab0
/*
 * Notes:
 * CFlyerController::UpdateMovement (0x00688ab0, 203 bytes) updates the player craft's 2D lateral/vertical position and banking roll angle during Jade Empire's Dragonfly flying mini-game from frame delta time and analog axis inputs.
 * 
 * Parameters & Key Offsets:
 * - Takes CFlyerInput* pInput containing float m_fAxisX (+0x38) and float m_fAxisY (+0x134).
 * - Reads frame delta time float g_pGameApp->m_fDeltaTime (+0x20).
 * - CFlyerController layout: CFlyerEntity* m_pEntity (+0x10), float m_fMoveSpeed (+0xd4), float m_fRollFactor (+0x130), float m_fRollAngle (+0x140), and Vector3 m_vPrevPosition (+0x17c).
 * - CFlyerEntity virtual methods: Vector3 SetPosition(Vector3) at slot 39 (+0x9c) and Vector3 GetPosition() at slot 43 (+0xac), both returning 12-byte Vector3 via hidden sret pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Reads fDeltaTime, fAxisX, and fAxisY, then retrieves current craft position `vPos = m_pEntity->GetPosition()`.
 * 2. Integrates `vPos.x += fAxisX * m_fMoveSpeed * fDeltaTime` and `vPos.y += fAxisY * m_fMoveSpeed * fDeltaTime`.
 * 3. Snapshots `m_vPrevPosition = m_pEntity->GetPosition()` before applying the updated coordinates via `m_pEntity->SetPosition(vPos)`.
 * 4. Updates `m_fRollAngle = fAxisX * m_fRollFactor`.
 * 
 * Codegen Notes:
 * With 0x20 bytes of local stack holding fDeltaTime (4B), fAxisY (4B), vPos (12B), and a shared 12B sret temporary for the second GetPosition and SetPosition calls, MSVC 7.1 reuses the dead pInput argument slot for fAxisX and interleaves the x87 integration with the second GetPosition setup across all 59 branchless instructions.
 */

#include "je_common.h"

struct CGameApp {
    uint8_t m_pad00[0x20];
    float m_fDeltaTime; // +0x20
};

extern CGameApp* g_pGameApp;

struct CFlyerInput {
    uint8_t m_pad00[0x38];
    float m_fAxisX;     // +0x38
    uint8_t m_pad3C[0xF8];
    float m_fAxisY;     // +0x134
};

struct CFlyerEntity {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual Vector3 SetPosition(Vector3 vNewPos); // +0x9c (slot 39)
    virtual void V40(); virtual void V41(); virtual void V42();
    virtual Vector3 GetPosition();                // +0xac (slot 43)
};

class CFlyerController {
public:
    uint8_t m_pad00[0x10];
    CFlyerEntity* m_pEntity;  // +0x10
    uint8_t m_pad14[0xC0];
    float m_fMoveSpeed;       // +0xD4
    uint8_t m_padD8[0x58];
    float m_fRollFactor;      // +0x130
    uint8_t m_pad134[0x0C];
    float m_fRollAngle;       // +0x140
    uint8_t m_pad144[0x38];
    Vector3 m_vPrevPosition;  // +0x17C

    void UpdateMovement(CFlyerInput* pInput);
};

void CFlyerController::UpdateMovement(CFlyerInput* pInput) {
    float fDeltaTime = g_pGameApp->m_fDeltaTime;
    float fAxisX = pInput->m_fAxisX;
    float fAxisY = pInput->m_fAxisY;

    Vector3 vPos = m_pEntity->GetPosition();
    vPos.x += fAxisX * m_fMoveSpeed * fDeltaTime;
    vPos.y += fAxisY * m_fMoveSpeed * fDeltaTime;

    m_vPrevPosition = m_pEntity->GetPosition();
    m_pEntity->SetPosition(vPos);
    m_fRollAngle = fAxisX * m_fRollFactor;
}
