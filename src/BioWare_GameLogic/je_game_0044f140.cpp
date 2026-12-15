// Function: je_game_0044f140
// Address:  0x0044f140 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:11:13.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044f140
/*
 * Notes:
 * Triggers the player's dialog reply animation (`CDialogController::PlayReplyAnimation(int nLinkIndex)`) for a selected dialog link in the conversation system.
 * 
 * Data Structures & Offsets:
 * `CDialogController` holds `m_pEntries` (`+0x08`, stride `0x84` bytes), `m_pReplies` (`+0x10`, stride `0x2C` bytes), and `m_nCurrentEntry` (`+0x38`). Each `CDialogEntry` holds `m_pLinks` (`+0x1C`, stride `0x18` bytes) with `m_nReplyIndex` at `+0x14`. Each `CDialogReply` stores a 16-bit animation ID `m_nAnimation` at `+0x28`. The player's `CAnimController` (vtable `+0x18` on `GetPlayerCreature()`, obtained from `g_pAppManager->m_pWorld` at `[ds:0x76C924 + 0xA0]`) tracks `m_nCurrentAnim` at `+0x52C`.
 * 
 * Algorithm & Side Effects:
 * 1. Resolves `nReplyIdx = m_pEntries[m_nCurrentEntry].m_pLinks[nLinkIndex].m_nReplyIndex` and loads `nAnim = m_pReplies[nReplyIdx].m_nAnimation`. If `nAnim >= 1000`, subtracts `1000` to normalize dialog-relative animation indices.
 * 2. If the raw `m_nAnimation` field is `0xFFFF` (no custom reply animation), immediately plays default idle animation `0x14A` at speed `1.0f` with flags `0x800` and no callback (`0x4B72A0`), then returns.
 * 3. Otherwise, if the player's `m_nCurrentAnim != nAnim`, constructs a `0x30`-byte `CAnimCallback(0, CAnimParam(0), 3)` (`0x406560`, SEH state 0) with `m_nNextAnim = 0x14A` at `+0x2C`, plays `nAnim` with `&callback`, and destroys `callback` (`0x407140`).
 * 
 * Codegen Details:
 * Using `int m_nData[11]` instead of a `char` array in `CAnimCallback` avoids MSVC `/GS` stack cookie insertion, and comparing `m_pReplies[nReplyIdx].m_nAnimation == 0xFFFF` directly (CSE'd in `AX`) emits `cmp si, 0x3e8; jb; add esi, 0xfc18`.
 */

#include "je_common.h"

struct CAnimParam {
    int m_nValue;

    CAnimParam(int nValue) : m_nValue(nValue) {}
};

class CAnimCallback {
public:
    int m_nData[11];
    int m_nNextAnim;

    CAnimCallback(int nType, CAnimParam param, int nMode);
    ~CAnimCallback();
};

class CAnimController {
public:
    int m_nData[0x52C / 4];
    int m_nCurrentAnim;

    void PlayAnimation(unsigned short nAnimId, float fSpeed, int nFlags, int nParam4, CAnimCallback* pCallback);
};

class CCreature {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CAnimController* GetAnimController();
};

class CWorldManager {
public:
    CCreature* GetPlayerCreature();
};

struct CAppManager {
    int m_nPad[0xA0 / 4];
    CWorldManager* m_pWorld;
};

extern CAppManager* g_pAppManager;

struct CDialogLink {
    int m_nPad[0x14 / 4];
    int m_nReplyIndex;
};

struct CDialogEntry {
    int m_nPad00[0x1C / 4];
    CDialogLink* m_pLinks;
    int m_nPad20[0x64 / 4];
};

struct CDialogReply {
    int m_nPad00[0x28 / 4];
    unsigned short m_nAnimation;
    unsigned short m_nPad2A;
};

class CDialogController {
public:
    int m_nPad00[2];
    CDialogEntry* m_pEntries;
    int m_nPad0C;
    CDialogReply* m_pReplies;
    int m_nPad14[9];
    int m_nCurrentEntry;

    void PlayReplyAnimation(int nLinkIndex);
};

void CDialogController::PlayReplyAnimation(int nLinkIndex) {
    int nReplyIdx = m_pEntries[m_nCurrentEntry].m_pLinks[nLinkIndex].m_nReplyIndex;
    unsigned short nAnim = m_pReplies[nReplyIdx].m_nAnimation;
    if (nAnim >= 1000) {
        nAnim -= 1000;
    }

    if (m_pReplies[nReplyIdx].m_nAnimation == 0xFFFF) {
        g_pAppManager->m_pWorld->GetPlayerCreature()->GetAnimController()->PlayAnimation(
            0x14A, 1.0f, 0x800, 0, 0
        );
        return;
    }

    int nCurrentAnim = g_pAppManager->m_pWorld->GetPlayerCreature()->GetAnimController()->m_nCurrentAnim;
    if (nCurrentAnim != nAnim) {
        CAnimCallback callback(0, 0, 3);
        callback.m_nNextAnim = 0x14A;
        g_pAppManager->m_pWorld->GetPlayerCreature()->GetAnimController()->PlayAnimation(
            nAnim, 1.0f, 0x800, 0, &callback
        );
    }
}
