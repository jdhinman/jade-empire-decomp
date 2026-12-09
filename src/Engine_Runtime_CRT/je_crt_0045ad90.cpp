// Function: je_crt_0045ad90
// Address:  0x0045ad90 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:06:22.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045ad90
/*
 * Notes:
 * Role / Subsystem:
 * `CQuestStep::SetCompleted` updates the completion flag of a quest/journal step (`CQuestStep`), copies its completion text to the parent quest entry when present, and either displays the next step's prompt or transitions the parent quest stage to completed, quest-complete, or the next stage. Called from `0x0045B010`, `0x0045B0B0`, and `0x00495120`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CQuestStep`:
 *   - `+0x28`: `SLocalizedText m_promptText` (20 bytes: 12-byte `CExoString12` at `+0x0`, `int32_t m_nStrRef` at `+0xC`, `uint32_t m_nFlags` at `+0x10`)
 *   - `+0x3C`: `SLocalizedText m_completionText`
 *   - `+0x50`: `CQuestStage* m_pStage` (`CQuestEntry* m_pQuest` at `+0x10`)
 *   - `+0x56`: `int8_t m_nStepIndex`
 *   - `+0x58`: `int8_t m_nNextStage` (`-1` = stay idle, `-2` = complete quest, `>= 0` = stage index to activate)
 *   - `+0x59`: 1-bit bitfield `uint8_t m_bCompleted : 1`
 * - `bCompleted` (`[esp+0x4]`, `ret 0x4`): new boolean completion state.
 * - `CQuestEntry`: `+0x14` `SLocalizedText m_descText`, `+0x38` status bitfields (`m_bActive` bit 1, `m_bCompleted` bit 2, `m_bFailed` bit 3).
 * - Callees: `CExoString12::operator=` (`0x00653700`), `AreAllStepsComplete` (`0x0045A2F0`), `GetStep` (`0x0045A230`), `SetActivePrompt` (`0x00459A00`), `SetActive` (`0x0045A280`), `GetStage` (`0x00459D70`).
 * 
 * Algorithm & Compiler Codegen:
 * Updates `m_bCompleted` (`xor/and 1/xor`) and exits if `!m_bCompleted || !m_pStage`. Copies valid `m_completionText` to `m_pQuest->m_descText`, then if `!AreAllStepsComplete()` advances to `GetStep(m_nStepIndex + 1)` and shows its prompt if valid; otherwise deactivates `m_pStage`, handles `-1` (no-op) and `-2` (`MarkCompleted()` + `SetActive(false)`), or activates `pQuest->GetStage(m_nNextStage)`. Caching `pQuest` aligns the final `movsx edx, al; push edx` scratch register for an exact 85/85 match.
 */

#include "je_common.h"

struct CExoString12 {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString12& operator=(const CExoString12& rhs);
};

struct SLocalizedText {
    CExoString12 m_sText;
    int32_t m_nStrRef;
    uint32_t m_nFlags;

    bool IsValid() const {
        return m_nStrRef != -1 || (m_sText.m_sString != 0 && m_sText.m_sString[0] != '\0');
    }

    void CopyFrom(const SLocalizedText& rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sText = rhs.m_sText;
        m_nFlags = rhs.m_nFlags;
    }
};

struct CQuestStage;

struct CQuestEntry {
    uint8_t m_pad00[0x14];
    SLocalizedText m_descText;
    uint8_t m_pad28[0x10];
    uint8_t m_bUnused0 : 1;
    uint8_t m_bActive : 1;
    uint8_t m_bCompleted : 1;
    uint8_t m_bFailed : 1;

    void SetActivePrompt(const SLocalizedText* pText);
    CQuestStage* GetStage(int32_t nStageIndex);

    void MarkCompleted() {
        m_bFailed = 0;
        m_bCompleted = 1;
    }

    void SetActive(bool bActive) {
        m_bActive = bActive;
    }
};

struct CQuestStep;

struct CQuestStage {
    uint8_t m_pad00[0x10];
    CQuestEntry* m_pQuest;

    int32_t AreAllStepsComplete();
    CQuestStep* GetStep(int32_t nStepIndex);
    void SetActive(int32_t bActive);
};

struct CQuestStep {
    uint8_t m_pad00[0x28];
    SLocalizedText m_promptText;
    SLocalizedText m_completionText;
    CQuestStage* m_pStage;
    uint8_t m_pad54[0x2];
    int8_t m_nStepIndex;
    uint8_t m_pad57;
    int8_t m_nNextStage;
    uint8_t m_bCompleted : 1;

    void SetCompleted(bool bCompleted);
};

void CQuestStep::SetCompleted(bool bCompleted) {
    m_bCompleted = bCompleted;
    if (!m_bCompleted || !m_pStage) {
        return;
    }

    if (m_completionText.IsValid()) {
        m_pStage->m_pQuest->m_descText.CopyFrom(m_completionText);
    }

    if (!m_pStage->AreAllStepsComplete()) {
        CQuestStep* pNextStep = m_pStage->GetStep(m_nStepIndex + 1);
        if (pNextStep && pNextStep->m_promptText.IsValid()) {
            m_pStage->m_pQuest->SetActivePrompt(&pNextStep->m_promptText);
        }
    } else {
        m_pStage->SetActive(0);
        if (m_nNextStage == -1) {
            return;
        }
        if (m_nNextStage == -2) {
            m_pStage->m_pQuest->MarkCompleted();
            m_pStage->m_pQuest->SetActive(false);
            return;
        }
        CQuestEntry* pQuest = m_pStage->m_pQuest;
        pQuest->GetStage(m_nNextStage)->SetActive(1);
    }
}
