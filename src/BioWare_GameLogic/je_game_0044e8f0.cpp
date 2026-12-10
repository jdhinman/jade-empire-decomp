// Function: je_game_0044e8f0
// Address:  0x0044e8f0 (362 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:23:07.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e8f0
/*
 * Notes:
 * CDialogController::GetFirstValidEntry iterates through a dialogue node link table to find the first entry whose speaker exists, whose conditional script passes, and whose disabled flag is clear, copying all dialogue presentation fields out to caller buffers.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CDialogController*`, in `ecx`/`esi`): holds `SDialogEntry* m_pEntries` (stride `0x84` = 132 bytes) at `+0x08`, `unsigned long m_nLinkCount` at `+0x14`, `SDialogLink* m_pLinks` (stride `0x18` = 24 bytes) at `+0x18`, and `m_oidActiveSpeaker` at `+0x58`.
 * - `SDialogLink`: stores condition data at `+0x00`, `m_nParam1` at `+0x0c`, `m_nParam2` at `+0x10`, and `m_nEntryIndex` at `+0x14`.
 * - `SDialogEntry`: stores `m_nSpeakerTag` (`+0x00`), `SDialogText m_Text` (`+0x08`, 20 bytes: `CExoString` + `m_nStrRef` + `m_nFlags`), `m_bDisabled` (`+0x20`), `CExoString m_sSound` (`+0x24`), `CExoString m_sAnim` (`+0x48`), `CExoString m_sVoice` (`+0x6c`), `m_nDelay` (`+0x7c`), and `m_nCameraId` (`+0x80`).
 * 
 * Algorithm & Side Effects:
 * Loops `i = 0 .. m_nLinkCount - 1`. Resolves `pObj = FindSpeaker(pSpeaker, m_pEntries[idx].m_nSpeakerTag, 0)`, checks `EvaluateCondition(pSpeaker, &m_pLinks[i], m_nParam1, m_nParam2)`, and checks `m_bDisabled == 0`. On the first matching entry, writes `pObj->m_oidSelf` to `*pOutSpeakerId` and `m_oidActiveSpeaker`, copies `m_Text`, `m_sVoice`, `m_sSound`, `m_sAnim`, `m_nDelay`, and `m_nCameraId` to the output pointers, and returns `1`; returns `0` if none qualify.
 * 
 * Codegen Notes:
 * Caching `pObj->m_oidSelf` in a local `oid` and defining `SDialogText::operator=` to copy `m_nStrRef` before `m_sText` and `m_nFlags` after reproduces all 133 instructions at 100%.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString& operator=(const CExoString& rhs);
};

struct SDialogText {
    CExoString m_sText;
    int m_nStrRef;
    int m_nFlags;
    SDialogText& operator=(const SDialogText& rhs) {
        m_nStrRef = rhs.m_nStrRef;
        m_sText = rhs.m_sText;
        m_nFlags = rhs.m_nFlags;
        return *this;
    }
};

struct SDialogEntry {
    unsigned long m_nSpeakerTag;
    int m_nPad4;
    SDialogText m_Text;
    int m_nPad1C;
    int m_bDisabled;
    CExoString m_sSound;
    int m_nPad30[6];
    CExoString m_sAnim;
    int m_nPad54[6];
    CExoString m_sVoice;
    int m_nPad78;
    int m_nDelay;
    int m_nCameraId;
};

struct SDialogLink {
    int m_nCondData[3];
    int m_nParam1;
    int m_nParam2;
    unsigned long m_nEntryIndex;
};

struct CGameObject {
    int m_nPad0[2];
    unsigned long m_oidSelf;
};

class CDialogController {
public:
    int m_nPad0[2];
    SDialogEntry* m_pEntries;
    int m_nPadC[2];
    unsigned long m_nLinkCount;
    SDialogLink* m_pLinks;
    int m_nPad1C[15];
    unsigned long m_oidActiveSpeaker;

    CGameObject* FindSpeaker(CGameObject* pSpeaker, unsigned long nSpeakerTag, int nFlag);
    int EvaluateCondition(CGameObject* pSpeaker, SDialogLink* pLink, int nParam1, int nParam2);

    int GetFirstValidEntry(
        CGameObject* pSpeaker,
        unsigned long* pOutSpeakerId,
        SDialogText* pOutText,
        CExoString* pOutVoice,
        CExoString* pOutSound,
        CExoString* pOutAnim,
        int* pOutDelay,
        int* pOutCameraId);
};

int CDialogController::GetFirstValidEntry(
    CGameObject* pSpeaker,
    unsigned long* pOutSpeakerId,
    SDialogText* pOutText,
    CExoString* pOutVoice,
    CExoString* pOutSound,
    CExoString* pOutAnim,
    int* pOutDelay,
    int* pOutCameraId)
{
    for (unsigned long i = 0; i < m_nLinkCount; ++i) {
        CGameObject* pObj = FindSpeaker(pSpeaker, m_pEntries[m_pLinks[i].m_nEntryIndex].m_nSpeakerTag, 0);
        if (pObj != 0 &&
            EvaluateCondition(pSpeaker, &m_pLinks[i], m_pLinks[i].m_nParam1, m_pLinks[i].m_nParam2) &&
            m_pEntries[m_pLinks[i].m_nEntryIndex].m_bDisabled == 0) {
            unsigned long oid = pObj->m_oidSelf;
            *pOutSpeakerId = oid;
            m_oidActiveSpeaker = oid;
            *pOutText = m_pEntries[m_pLinks[i].m_nEntryIndex].m_Text;
            *pOutVoice = m_pEntries[m_pLinks[i].m_nEntryIndex].m_sVoice;
            *pOutSound = m_pEntries[m_pLinks[i].m_nEntryIndex].m_sSound;
            *pOutAnim = m_pEntries[m_pLinks[i].m_nEntryIndex].m_sAnim;
            *pOutDelay = m_pEntries[m_pLinks[i].m_nEntryIndex].m_nDelay;
            *pOutCameraId = m_pEntries[m_pLinks[i].m_nEntryIndex].m_nCameraId;
            return 1;
        }
    }
    return 0;
}
