// Function: je_game_00419260
// Address:  0x00419260 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:17:42.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419260
/*
 * Notes:
 * CGameCombatLogger::LogCombatAction (0x00419260, __thiscall / __stdcall, 8 stack args, ret 0x20) is a release-compiled diagnostic/logging routine in BioWare_GameLogic.cpp whose logging body was stripped or compiled out in shipping builds, leaving six stack-allocated CExoString temporaries constructed and immediately destroyed.
 * 
 * Parameters & Stack Layout:
 * - 8 32-bit stack parameters (0x20 bytes cleaned on return via ret 0x20), unused in the release build.
 * - 0x48-byte local frame holding six 12-byte CExoString objects at [esp+0x3C], [esp+0x30], [esp+0x24], [esp+0x18], [esp+0x0C], and [esp+0x00], each constructed via CExoString::CExoString (0x00653480) and destroyed in reverse order via CExoString::~CExoString (0x005A1A50).
 * 
 * Algorithm & Compiler Codegen:
 * MSVC 7.1 (/O2 /EHsc) installs an fs:0 SEH frame and steps the unwind state from -1 -> 0 -> 1 -> 2 -> 3 -> 4 during construction, then back 4 -> 3 -> 2 -> 1 -> 0 -> -1 during destruction. Noticeably, the binary emits a redundant mov BYTE PTR [esp+0x50], 0x4 immediately before the sixth destructor; a folded early-return guard (e.g., if (nAttackType == 0) return;) triggers this exact EH state emission before MSVC merges the branches.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString();
    ~CExoString();
};

class CGameCombatLogger {
public:
    void LogCombatAction(
        uint32_t nAttackerId,
        uint32_t nTargetId,
        int32_t nAttackType,
        int32_t nDamage,
        int32_t nStyleId,
        int32_t nFlags,
        int32_t nResult,
        int32_t nDetail);
};

void CGameCombatLogger::LogCombatAction(
    uint32_t nAttackerId,
    uint32_t nTargetId,
    int32_t nAttackType,
    int32_t nDamage,
    int32_t nStyleId,
    int32_t nFlags,
    int32_t nResult,
    int32_t nDetail)
{
    (void)nAttackerId;
    (void)nTargetId;
    (void)nAttackType;
    (void)nDamage;
    (void)nStyleId;
    (void)nFlags;
    (void)nResult;
    (void)nDetail;

    CExoString sAttackerName;
    CExoString sTargetName;
    CExoString sStyleName;
    CExoString sActionLabel;
    CExoString sResultLabel;
    CExoString sSummaryLine;
    if (nAttackType == 0) {
        return;
    }
}
