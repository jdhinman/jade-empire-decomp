// Function: je_crt_004e3a40
// Address:  0x004e3a40 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:58:35.417Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3a40
/*
 * Notes:
 * Loads and applies an environment/post-process preset from 2DA table 0x6e (`EnvironmentEffectController::ApplyPresetByRow(int32_t nRow)`, 285 B).
 * 
 * Algorithm & side effects:
 * - Fetches 2DA table `0x6e` (110) via `g_pRules->m_p2DArrays->Get2DA(0x6e)`.
 * - Reads column `"File"` at row `nRow` into a 12-byte `ExoString sFile` (EH state 0; implicit temporary `ExoString("File")` at EH state 1).
 * - If `!sFile.IsEmpty()` (`m_sString != 0 && m_sString[0] != '\0'`), initializes `float fBlendTime = 0.0f` (reusing the `nRow` stack slot), reads column `"BlendTime"` at row `nRow` via `GetFLOATEntry` (EH state 2), converts `sFile` into a 16-byte `ExoResRef` (`char m_resRef[16]`) inside inline `ApplyPresetFromString(sFile, fBlendTime)`, and invokes `__cdecl ApplyEnvironmentPreset(resRef, fBlendTime)`.
 * - Destroys `sFile` and always returns `1`.
 * 
 * Codegen: implicit `const char*` -> `const ExoString&` conversions for `"File"` and `"BlendTime"` overlay at `-0x20` with the named `ExoResRef` inside `ApplyPresetFromString`, which triggers the exact VC7.1 `/GS` stack cookie at `-0x10` and `fBlendTime` spill at `-0x30` (`sub esp, 0x24`).
 */

#include "je_common.h"

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    ExoString();
    ExoString(const char* szText);
    ~ExoString();

    bool IsEmpty() const {
        return !m_sString || m_sString[0] == '\0';
    }
};

struct ExoResRef {
    char m_resRef[16];

    ExoResRef(const ExoString& sStr);
};

struct TwoDA {
    int GetCExoStringEntry(int32_t nRow, const ExoString& sCol, ExoString* pOut);
    int GetFLOATEntry(int32_t nRow, const ExoString& sCol, float* pOut);
};

struct TwoDArrayManager {
    TwoDA* Get2DA(int32_t nIndex);
};

struct RulesSystem {
    TwoDArrayManager* m_p2DArrays;
};

extern RulesSystem* g_pRules;
extern "C" void __cdecl ApplyEnvironmentPreset(const ExoResRef& resRef, float fBlendTime);

static inline void ApplyPresetFromString(const ExoString& sFile, float fBlendTime) {
    ExoResRef resRef(sFile);
    ApplyEnvironmentPreset(resRef, fBlendTime);
}

struct EnvironmentEffectController {
    int ApplyPresetByRow(int32_t nRow);
};

int EnvironmentEffectController::ApplyPresetByRow(int32_t nRow) {
    TwoDA* p2DA = g_pRules->m_p2DArrays->Get2DA(0x6e);
    ExoString sFile;
    p2DA->GetCExoStringEntry(nRow, "File", &sFile);

    if (!sFile.IsEmpty()) {
        float fBlendTime = 0.0f;
        p2DA->GetFLOATEntry(nRow, "BlendTime", &fBlendTime);
        ApplyPresetFromString(sFile, fBlendTime);
    }

    return 1;
}
