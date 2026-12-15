// Function: je_crt_00503730
// Address:  0x00503730 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:25:12.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503730
/*
 * Notes:
 * CSpeechController::StopSpeech (VA 0x00503730, 134 bytes) halts an active speech/voice-over playback controller and detaches it from both the global speech registry and its speaking creature.
 * 
 * Struct layout and offsets:
 * - CSpeechController +0x0C (m_oidSpeechId, uint32_t): unique object/instance identifier for this speech entry.
 * - CSpeechController +0x18 (m_oidSpeaker, uint32_t): object ID of the speaking CGameCreature, passed by const reference to CGameObjectManager::GetCreature.
 * - CSpeechController +0x64 (m_soundObject, CSoundObject): embedded audio playback object stopped via CSoundObject::Stop(1).
 * - CSpeechController +0xC0 (m_bRegistered, int32_t): non-zero flag indicating whether this controller is registered with the global speech manager.
 * - CClientExoApp (g_pClientExoApp at 0x0076C924) +0xA0: pointer to CGameObjectManager.
 * - CGameCreature +0x66C (m_oidActiveSpeech, uint32_t): active speech handle on the creature, cleared to 0xFFFFFFFF (OBJECT_INVALID) when matching m_oidSpeechId.
 * 
 * Algorithm and side effects:
 * 1. If m_bRegistered is non-zero, calls the cdecl helper UnregisterSpeechController(this) and resets m_bRegistered to 0.
 * 2. Resolves the speaking creature via g_pClientExoApp->m_pObjectManager->GetCreature(m_oidSpeaker). If non-null and its m_oidActiveSpeech equals m_oidSpeechId, clears m_oidActiveSpeech to 0xFFFFFFFF.
 * 3. Transitions the controller state to 6 (stopped/terminated) via SetState(6) and stops the embedded CSoundObject immediately via m_soundObject.Stop(1).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) preserves all three calls to GetCreature(m_oidSpeaker) because the global pointer dereference and non-inline method calls are not CSE-merged across call boundaries. Caching &m_oidSpeaker in EDI and this in ESI matches all 37 instructions identically, including alternating EAX/ECX/EAX loads of g_pClientExoApp.
 */

#include "je_common.h"

class CGameCreature {
public:
    uint8_t m_pad00[0x66C];
    uint32_t m_oidActiveSpeech;
};

class CGameObjectManager {
public:
    CGameCreature* GetCreature(const uint32_t& oidCreature);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xA0];
    CGameObjectManager* m_pObjectManager;
};

extern CClientExoApp* g_pClientExoApp;

class CSoundObject {
public:
    void Stop(int32_t bImmediate);
};

class CSpeechController;
extern "C" void UnregisterSpeechController(CSpeechController* pController);

class CSpeechController {
public:
    uint8_t m_pad00[0x0C];
    uint32_t m_oidSpeechId;
    uint8_t m_pad10[0x08];
    uint32_t m_oidSpeaker;
    uint8_t m_pad1C[0x48];
    CSoundObject m_soundObject;
    uint8_t m_pad65[0x5B];
    int32_t m_bRegistered;

    void SetState(int32_t nState);
    void StopSpeech();
};

void CSpeechController::StopSpeech() {
    if (m_bRegistered != 0) {
        UnregisterSpeechController(this);
        m_bRegistered = 0;
    }

    if (g_pClientExoApp->m_pObjectManager->GetCreature(m_oidSpeaker) != 0 &&
        g_pClientExoApp->m_pObjectManager->GetCreature(m_oidSpeaker)->m_oidActiveSpeech == m_oidSpeechId) {
        g_pClientExoApp->m_pObjectManager->GetCreature(m_oidSpeaker)->m_oidActiveSpeech = 0xFFFFFFFF;
    }

    SetState(6);
    m_soundObject.Stop(1);
}
