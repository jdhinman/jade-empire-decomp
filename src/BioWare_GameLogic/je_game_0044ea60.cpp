// Function: je_game_0044ea60
// Address:  0x0044ea60 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:53:11.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044ea60
/*
 * Notes:
 * Dialogue subtitle duration helper (`ComputeDialogueDelay`, `__cdecl`, returns `float` on x87 `ST(0)`) that resolves a localized string, expands speaker-dependent dialogue tokens, and computes display time at `0.1125f` seconds per character with an optional unsigned minimum clamp.
 * 
 * Parameters & Key Offsets:
 * - `pLocString` (`CExoLocString*`): localized string queried via `GetString(nGender)` (returning a 12-byte `CExoStringEx` by value under MSVC 7.1 `/EHsc` states 0 and 1).
 * - `oidSpeaker` (`int32_t`): looked up via `g_pAppManager->GetServerExoApp()->GetGameObject(oidSpeaker)` (`+0xa0`). Passing `int32_t` to `const uint32_t&` copies to `[esp+0x4]`, keeping the parameter slot `[esp+0x38]` unaliased for FPU temporaries.
 * - `g_pAppManager->GetTokenProcessor()` (`+0xbc`): when `pSpeaker` is non-null, sets `m_pSpeaker` (`+0x50`), `m_nGender` (`+0x0c`) from `GetSpeakerGender()`, `m_bActive = 1` (`+0x54`), `m_nState = 0` (`+0x58`), and invokes `ProcessTokens(&sText)`.
 * 
 * Algorithm & Codegen:
 * - Computes `fDelay = (float)sText.GetLength() * 0.1125f`. If `fDelay > 0.0f` and `(uint32_t)(int32_t)fDelay < nMinSeconds`, replaces `fDelay` with `(float)nMinSeconds` (unsigned int-to-float adds `2^32` on sign bit).
 * - Compiles under MSVC 7.1 `/O2 /G7`, emitting inline `fnstcw / or ah, 0xc / fldcw / fistp / fldcw` truncation and matching all 80 instructions exactly.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    CExoStringEx();
    ~CExoStringEx();
    CExoStringEx& operator=(const CExoStringEx& other);
    int32_t GetLength();
};

struct CExoLocString {
    CExoStringEx GetString(int32_t nGender);
};

struct CGameObject;

struct CServerExoApp {
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

struct CTokenProcessor {
    uint8_t m_pad00[0x0c];
    uint8_t m_nGender;
    uint8_t m_pad0D[0x43];
    CGameObject* m_pSpeaker;
    int32_t m_bActive;
    int32_t m_nState;

    uint8_t GetSpeakerGender();
    void ProcessTokens(CExoStringEx* pText);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
    uint8_t m_padA4[0x18];
    CTokenProcessor* m_pTokenProcessor;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
    CTokenProcessor* GetTokenProcessor() { return m_pTokenProcessor; }
};

extern CAppManager* g_pAppManager;

float ComputeDialogueDelay(CExoLocString* pLocString, int32_t oidSpeaker, int32_t nGender, uint32_t nMinSeconds) {
    CExoStringEx sText;
    sText = pLocString->GetString(nGender);

    CGameObject* pSpeaker = g_pAppManager->GetServerExoApp()->GetGameObject(oidSpeaker);
    if (pSpeaker) {
        CTokenProcessor* pToken = g_pAppManager->GetTokenProcessor();
        pToken->m_pSpeaker = pSpeaker;
        pToken->m_nGender = pToken->GetSpeakerGender();
        pToken->m_bActive = 1;
        pToken->m_nState = 0;
        pToken->ProcessTokens(&sText);
    }

    float fDelay = (float)sText.GetLength() * 0.1125f;
    if (fDelay > 0.0f && (uint32_t)(int32_t)fDelay < nMinSeconds) {
        fDelay = (float)nMinSeconds;
    }

    return fDelay;
}
