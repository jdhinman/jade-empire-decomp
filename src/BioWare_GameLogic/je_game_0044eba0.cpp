// Function: je_game_0044eba0
// Address:  0x0044eba0 (637 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:09:14.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044eba0
/*
 * Notes:
 * CNWSDialog::HandleReply (BioWare_GameLogic.cpp, __thiscall, ECX=this, 5 stack args, ret 0x14, SEH) processes a player's dialog reply selection and advances or terminates the conversation.
 * 
 * Parameters & Layout:
 * - nPlayerId (uint32_t), pObjectOwner (CNWSObject*), nReplyIndex (uint32_t), bEscapeDialog (int32_t), nCurrentEntryIndex (uint32_t).
 * - CNWSDialog fields: m_pEntries (+0x08, stride 0x84), m_pReplies (+0x10, stride 0x2C), m_oidLastObject (+0x2C), m_bLastFlag (+0x30), m_bEndOfDialog (+0x34), m_nCurrentEntryIndex (+0x38), m_bCurrentFlag (+0x3C), m_oidCurrentSpeaker (+0x40), m_oidPreviousSpeaker (+0x54), m_nReplyContext (+0x68), m_nActiveReplyParam (+0x78).
 * 
 * Algorithm & Side Effects:
 * Returns 1 immediately if !bEscapeDialog and nCurrentEntryIndex != m_nCurrentEntryIndex. When nPlayerId != 0 and bEscapeDialog is set, ends the dialog on m_oidLastObject and returns 1; otherwise updates current speaker/flag from last object. Validates nReplyIndex against m_pEntries[m_nCurrentEntryIndex].m_nReplies and resolves m_oidCurrentSpeaker. Clears dialog state on pObjectOwner, sends non-empty reply text via SendDialogReply (passing 20-byte CExoLocString by value, establishing the SEH frame), runs the reply script, verifies pObjectOwner remains in dialog (+0x74), and scans reply entry links for the first passing condition+script to dispatch SendDialogEntry, else sets m_bEndOfDialog = 1 and returns 0.
 */

#include "je_common.h"

struct CExoLocString
{
    char*   m_sString;  // 0x00
    uint8_t m_pad04[8]; // 0x04 .. 0x0B
    int32_t m_nStrRef;  // 0x0C
    uint8_t m_pad10[4]; // 0x10 .. 0x13

    CExoLocString(const CExoLocString& other);
    ~CExoLocString();
};

struct CNWSCreature
{
    uint8_t m_pad00[0x74]; // 0x00 .. 0x73
    int32_t m_nInDialog;   // 0x74

    void EndDialog();
    void ClearDialogState(int32_t nParam1, int32_t nParam2);

    int32_t IsInDialog()
    {
        return m_nInDialog != 0;
    }
};

class CNWSObject
{
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual uint32_t GetObjectId() = 0;        // 0x48 (slot 18)
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual CNWSCreature* AsNWSCreature() = 0; // 0x7C (slot 31)

    int32_t SendDialogEntry(uint32_t nEntryIndex, int32_t bFlag);
};

struct CNWSDialogLink
{
    uint8_t  m_pad00[0x0C]; // 0x00 .. 0x0B
    int32_t  m_nField0C;    // 0x0C
    int32_t  m_nField10;    // 0x10
    uint32_t m_nIndex;      // 0x14
}; // size = 0x18 (24 bytes)

struct CNWSDialogEntry
{
    int32_t         m_nField00;    // 0x00
    uint8_t         m_pad04[0x18]; // 0x04 .. 0x1B
    CNWSDialogLink* m_pReplies;    // 0x1C
    uint32_t        m_nReplies;    // 0x20
    uint8_t         m_pad24[0x60]; // 0x24 .. 0x83
}; // size = 0x84 (132 bytes)

struct CNWSDialogReply
{
    CExoLocString   m_sText;         // 0x00 .. 0x13 (size 0x14)
    CNWSDialogLink* m_pEntries;      // 0x14
    uint32_t        m_nEntries;      // 0x18
    uint8_t         m_sScript[0x10]; // 0x1C .. 0x2B
}; // size = 0x2C (44 bytes)

class CServerExoApp
{
public:
    CNWSObject* GetGameObject(uint32_t& oid);
    void SendDialogReply(uint32_t oidSpeaker, CExoLocString sText, void* pDialogData);
};

struct CAppManager
{
    uint8_t        m_pad00[0xA0];   // 0x00 .. 0x9F
    CServerExoApp* m_pServerExoApp; // 0xA0

    CServerExoApp* GetServerExoApp()
    {
        return m_pServerExoApp;
    }
};

extern CAppManager* g_pAppManager;

class CNWSDialog
{
public:
    uint8_t          m_pad00[0x08];        // 0x00 .. 0x07
    CNWSDialogEntry* m_pEntries;           // 0x08
    uint8_t          m_pad0C[0x04];        // 0x0C .. 0x0F
    CNWSDialogReply* m_pReplies;           // 0x10
    uint8_t          m_pad14[0x18];        // 0x14 .. 0x2B
    uint32_t         m_oidLastObject;      // 0x2C
    uint8_t          m_bLastFlag;          // 0x30
    uint8_t          m_pad31[0x03];        // 0x31 .. 0x33
    int32_t          m_bEndOfDialog;       // 0x34
    uint32_t         m_nCurrentEntryIndex; // 0x38
    uint8_t          m_bCurrentFlag;       // 0x3C
    uint8_t          m_pad3D[0x03];        // 0x3D .. 0x3F
    uint32_t         m_oidCurrentSpeaker;  // 0x40
    uint8_t          m_pad44[0x10];        // 0x44 .. 0x53
    uint32_t         m_oidPreviousSpeaker; // 0x54
    uint8_t          m_pad58[0x10];        // 0x58 .. 0x67
    uint32_t         m_nReplyContext;      // 0x68
    uint8_t          m_pad6C[0x0C];        // 0x6C .. 0x77
    int32_t          m_nActiveReplyParam;  // 0x78

    void RunScript(CNWSObject* pOwner, void* pScript);
    int32_t CheckEntryCondition(CNWSObject* pOwner, int32_t nEntryParam, int32_t bFlag);
    int32_t CheckLinkScript(CNWSObject* pOwner, CNWSDialogLink* pLink, int32_t nParam0C, int32_t nParam10);

    int32_t HandleReply(
        uint32_t nPlayerId,
        CNWSObject* pObjectOwner,
        uint32_t nReplyIndex,
        int32_t bEscapeDialog,
        uint32_t nCurrentEntryIndex);
};

int32_t CNWSDialog::HandleReply(
    uint32_t nPlayerId,
    CNWSObject* pObjectOwner,
    uint32_t nReplyIndex,
    int32_t bEscapeDialog,
    uint32_t nCurrentEntryIndex)
{
    if (!bEscapeDialog && nCurrentEntryIndex != m_nCurrentEntryIndex)
    {
        return 1;
    }

    if (nPlayerId != 0)
    {
        if (bEscapeDialog)
        {
            uint32_t oid = m_oidLastObject;
            CNWSObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oid);
            if (pObj != 0 && pObj->AsNWSCreature() != 0)
            {
                pObj->AsNWSCreature()->EndDialog();
            }
            return 1;
        }
        m_oidCurrentSpeaker = m_oidLastObject;
        m_bCurrentFlag = m_bLastFlag;
    }

    if (nReplyIndex >= m_pEntries[m_nCurrentEntryIndex].m_nReplies)
    {
        return 0;
    }

    uint32_t oidSpeaker = m_oidCurrentSpeaker;
    CNWSObject* pSpeaker = g_pAppManager->GetServerExoApp()->GetGameObject(oidSpeaker);
    if (pSpeaker == 0)
    {
        return 0;
    }

    CNWSDialogLink* pReplyLink = &m_pEntries[m_nCurrentEntryIndex].m_pReplies[nReplyIndex];
    uint32_t nReply = pReplyLink->m_nIndex;
    m_nActiveReplyParam = pReplyLink->m_nField10;

    if (m_oidLastObject != 0xFFFFFFFF)
    {
        m_oidPreviousSpeaker = m_oidCurrentSpeaker;
    }

    if (pObjectOwner->AsNWSCreature() != 0)
    {
        pObjectOwner->AsNWSCreature()->ClearDialogState(0, -1);
    }

    if (m_pReplies[nReply].m_sText.m_nStrRef != -1 ||
        (m_pReplies[nReply].m_sText.m_sString != 0 && m_pReplies[nReply].m_sText.m_sString[0] != '\0'))
    {
        g_pAppManager->GetServerExoApp()->SendDialogReply(
            pSpeaker->GetObjectId(),
            m_pReplies[nReply].m_sText,
            &m_nReplyContext);
    }

    RunScript(pObjectOwner, &m_pReplies[nReply].m_sScript);

    int32_t bInDialog = 0;
    if (pObjectOwner->AsNWSCreature() != 0)
    {
        bInDialog = pObjectOwner->AsNWSCreature()->IsInDialog();
    }
    if (!bInDialog)
    {
        return 0;
    }

    for (uint32_t i = 0; i < m_pReplies[nReply].m_nEntries; i++)
    {
        uint32_t nEntryIdx = m_pReplies[nReply].m_pEntries[i].m_nIndex;
        if (CheckEntryCondition(pObjectOwner, m_pEntries[nEntryIdx].m_nField00, 1))
        {
            if (CheckLinkScript(
                pObjectOwner,
                &m_pReplies[nReply].m_pEntries[i],
                m_pReplies[nReply].m_pEntries[i].m_nField0C,
                m_pReplies[nReply].m_pEntries[i].m_nField10))
            {
                return pObjectOwner->SendDialogEntry(m_pReplies[nReply].m_pEntries[i].m_nIndex, 0);
            }
        }
    }

    m_bEndOfDialog = 1;
    return 0;
}
