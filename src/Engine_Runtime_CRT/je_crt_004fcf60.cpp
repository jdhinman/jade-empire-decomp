// Function: je_crt_004fcf60
// Address:  0x004fcf60 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:03:18.299Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fcf60
/*
 * Notes:
 * CDialogSession::StartSession prepares and starts a conversation session by resolving the speaker object, verifying its dialog resource (slot 0x1C) is loaded, initializing participants and dialog camera mode, and transitioning to stage 2 — or aborting via `EndSession()` on any validation failure.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CDialogSession*` with layout:
 *   - `+0x04`: `int m_bActive`
 *   - `+0x0C`: `int m_nCurrentLine`
 *   - `+0x18`: `uint32_t m_nSpeakerID`
 * - `g_pGameApp`: global application singleton holding `CObjectManager* m_pObjectManager` (`+0xA0`, accessed via inline `GetObjectManager()`) and `SetDialogActive(int)`.
 * - `CGameObject`: polymorphic base exposing virtual `AsSpeaker()` at vtable `+0x24` (slot 9), returning `CSpeakerObject*` (virtual `GetResource(int)` at vtable `+0xC0` / slot 48).
 * - `CDialogResource`: exposes `IsLoaded()` to confirm dialog resource availability.
 * 
 * Algorithm and Side Effects:
 * 1. Calls `PrepareSession()`. If `m_bActive != 0`, returns immediately without restarting.
 * 2. Marks `m_bActive = 1` and resets `m_nCurrentLine = 0`.
 * 3. Looks up `pSpeaker = g_pGameApp->GetObjectManager()->GetObjectByID(m_nSpeakerID)`.
 * 4. If `pSpeaker != 0`, `pSpeaker->AsSpeaker() != 0`, `pRes = pSpeaker->AsSpeaker()->GetResource(0x1C)` is non-null, and `pRes->IsLoaded()` is true:
 *    - Calls `InitParticipants(0)`.
 *    - If `NeedsDialogCamera()` returns non-zero, calls `g_pGameApp->SetDialogActive(1)`.
 *    - Calls `SetStage(2)` and returns.
 * 5. On any failure in step 4, tail-calls `EndSession()`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` lazily pushes `edi` after the `m_bActive` guard, routes `EndSession()` into a shared sibling tail jump (`pop edi; mov ecx, esi; pop esi; jmp`), and uses inline `GetObjectManager()` to align the `eax`/`ecx`/`edx` register sequence.
 */

#include "je_common.h"

struct CDialogResource {
    int IsLoaded();
};

struct CSpeakerObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual CDialogResource* GetResource(int nSlot); // +0xC0 (slot 48)
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08();
    virtual CSpeakerObject* AsSpeaker(); // +0x24 (slot 9)
};

struct CObjectManager {
    CGameObject* GetObjectByID(const uint32_t& nObjectID);
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;

    CObjectManager* GetObjectManager() { return m_pObjectManager; }
    void SetDialogActive(int bActive);
};

extern CGameApp* g_pGameApp;

struct CDialogSession {
    uint8_t m_pad00[0x04];
    int m_bActive;            // +0x04
    uint8_t m_pad08[0x04];
    int m_nCurrentLine;       // +0x0C
    uint8_t m_pad10[0x08];
    uint32_t m_nSpeakerID;    // +0x18

    void PrepareSession();
    void InitParticipants(int nFlags);
    int NeedsDialogCamera();
    void SetStage(int nStage);
    void EndSession();
    void StartSession();
};

void CDialogSession::StartSession() {
    PrepareSession();
    if (m_bActive != 0) {
        return;
    }

    m_bActive = 1;
    m_nCurrentLine = 0;

    CGameObject* pSpeaker = g_pGameApp->GetObjectManager()->GetObjectByID(m_nSpeakerID);
    if (pSpeaker != 0 && pSpeaker->AsSpeaker() != 0) {
        CDialogResource* pRes = pSpeaker->AsSpeaker()->GetResource(0x1C);
        if (pRes != 0 && pRes->IsLoaded()) {
            InitParticipants(0);
            if (NeedsDialogCamera()) {
                g_pGameApp->SetDialogActive(1);
            }
            SetStage(2);
            return;
        }
    }

    EndSession();
}
