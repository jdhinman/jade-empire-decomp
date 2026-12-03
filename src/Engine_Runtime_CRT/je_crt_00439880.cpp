// Function: je_crt_00439880
// Address:  0x00439880 (1288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:00:23.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439880
/*
 * Notes:
 * CCombatAI::LoadAIProfile retrieves 2DA table 0x18 (24) from the global 2DA manager (asserting at line 0x72b if the table array has fewer than 25 entries) and populates six 32-bit AI behavior weights (+0x30..+0x44), aggressiveness (+0x7c, clamped to [0, 9]), and tactic (+0x78). If the owning CNWSCreature (+0x04) has flag +0x64c set, it looks up the creature active combat style (vtable +0x11c) in the 0xbc-byte CStyleEntry table (g_pAppManager->m_pAC->m_pOwner->m_styleTable) and reads the AI profile row index from CStyleEntry+0x64. Otherwise, if the creature has a non-zero 16-bit AI row index at +0x650, it loads from that row of 2DA 0x18. If neither yields a valid row, it falls back to copying the creature inline fields (+0x4fc..+0x510 for the 6 weights, +0x4f0 for aggressiveness, +0x4f4 for tactic). After normalizing the 6 weights and zeroing *m_80 (+0x80), it reads the difficulty modifier from 2DA table 0x5d (93) at row g_pAppManager->m_pB8->m_nDifficulty (+0xb0), column 9, adds it to m_7c, and re-clamps m_7c to [0, 9]. Modders tuning enemy combat aggression can edit 2DA table 24 per style/creature or adjust column 9 of 2DA table 93 to shift aggressiveness globally per difficulty level.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString(const char* sz);
    ~CExoString();
};

struct CLog {
    void Assert(int32_t nLine, const char* szFile, int32_t bFatal);
};

struct CLogHolder {
    uint8_t m_pad[0x08];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct C2DA {
    void GetINTEntryByName(uint32_t nRow, const CExoString& sCol, int32_t* pOut);
    void GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
};

struct C2DAManager {
    uint32_t m_pad0;
    int32_t m_nCount;
    uint32_t m_pad1;
    C2DA** m_ppTables;

    C2DA* Get2DA(int32_t nId);
    __forceinline C2DA* Get2DAFast(int32_t nId) {
        if (m_nCount <= nId) {
            g_pLogHolder->m_pLog->Assert(0x72b, "2da.h", 0);
        }
        return m_ppTables[nId];
    }
};

struct C2DAHolder {
    C2DAManager* m_pMgr;
};

extern C2DAHolder* g_p2DAHolder;

struct CStyleEntry {
    uint8_t m_pad0[0x64];
    uint32_t m_nAIRow;
    uint8_t m_pad1[0xbc - 0x68];
};

struct CStyleTable {
    CStyleEntry* m_pEntries;
};

struct CStyleOwner {
    uint8_t m_pad[0x4c];
    CStyleTable m_styleTable;
};

struct SubAC {
    uint8_t m_pad[0x0c];
    CStyleOwner* m_pOwner;
};

struct SubB8 {
    uint8_t m_pad[0xb0];
    int32_t m_nDifficulty;
};

struct CAppManager {
    uint8_t m_pad0[0xac];
    SubAC* m_pAC;
    uint8_t m_pad1[0xb8 - 0xb0];
    SubB8* m_pB8;
};

extern CAppManager* g_pAppManager;

struct CNWSCreature {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0c();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1c();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3c();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4c();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5c();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6c();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7c();
    virtual void Slot80(); virtual void Slot84(); virtual void Slot88(); virtual void Slot8c();
    virtual void Slot90(); virtual void Slot94(); virtual void Slot98(); virtual void Slot9c();
    virtual void Slota0(); virtual void Slota4(); virtual void Slota8(); virtual void Slotac();
    virtual void Slotb0(); virtual void Slotb4(); virtual void Slotb8(); virtual void Slotbc();
    virtual void Slotc0(); virtual void Slotc4(); virtual void Slotc8(); virtual void Slotcc();
    virtual void Slotd0(); virtual void Slotd4(); virtual void Slotd8(); virtual void Slotdc();
    virtual void Slote0(); virtual void Slote4(); virtual void Slote8(); virtual void Slotec();
    virtual void Slotf0(); virtual void Slotf4(); virtual void Slotf8(); virtual void Slotfc();
    virtual void Slot100(); virtual void Slot104(); virtual void Slot108(); virtual void Slot10c();
    virtual void Slot110(); virtual void Slot114(); virtual void Slot118();
    virtual int32_t GetActiveStyle();

    uint8_t m_pad0[0x4f0 - 0x04];
    uint16_t m_4f0;
    uint16_t m_4f2;
    uint16_t m_4f4;
    uint16_t m_4f6;
    uint32_t m_4f8;
    int32_t m_4fc;
    int32_t m_500;
    int32_t m_504;
    int32_t m_508;
    int32_t m_50c;
    int32_t m_510;
    uint8_t m_pad1[0x64c - 0x514];
    int32_t m_64c;
    uint16_t m_650;
};

struct CCombatAI {
    uint32_t m_pad0;
    CNWSCreature* m_pCreature;
    uint8_t m_pad1[0x30 - 0x08];
    int32_t m_30;
    int32_t m_34;
    int32_t m_38;
    int32_t m_3c;
    int32_t m_40;
    int32_t m_44;
    uint8_t m_pad2[0x78 - 0x48];
    int32_t m_78;
    int32_t m_7c;
    int32_t* m_80;

    void NormalizeWeights(int32_t nCount, int32_t* pWeights);
    void LoadAIProfile();
};

void CCombatAI::LoadAIProfile() {
    C2DA* p2DA = g_p2DAHolder->m_pMgr->Get2DAFast(0x18);
    int32_t bLoaded = 0;

    CNWSCreature* pCreature = m_pCreature;
    int32_t bUseStyle = pCreature->m_64c;
    if (bUseStyle != 0) {
        SubAC* pAC = g_pAppManager->m_pAC;
        CStyleTable* pStyleTable = &pAC->m_pOwner->m_styleTable;
        if (pStyleTable != 0) {
            uint32_t nRow = pStyleTable->m_pEntries[pCreature->GetActiveStyle()].m_nAIRow;
            if (nRow != 0) {
                p2DA->GetINTEntryByName(nRow, "c0", &m_30);
                p2DA->GetINTEntryByName(nRow, "c1", &m_34);
                p2DA->GetINTEntryByName(nRow, "c2", &m_38);
                p2DA->GetINTEntryByName(nRow, "c3", &m_3c);
                p2DA->GetINTEntryByName(nRow, "c4", &m_40);
                p2DA->GetINTEntryByName(nRow, "c5", &m_44);
                p2DA->GetINTEntryByName(nRow, "c6", &m_7c);
                if (m_7c < 0) {
                    m_7c = 0;
                } else if (m_7c > 9) {
                    m_7c = 9;
                }
                p2DA->GetINTEntryByName(nRow, "c7", &m_78);
                bLoaded = 1;
            }
        }
    } else if (m_pCreature->m_650 != 0) {
        uint32_t nRow = m_pCreature->m_650;
        p2DA->GetINTEntryByName(nRow, "c0", &m_30);
        p2DA->GetINTEntryByName(nRow, "c1", &m_34);
        p2DA->GetINTEntryByName(nRow, "c2", &m_38);
        p2DA->GetINTEntryByName(nRow, "c3", &m_3c);
        p2DA->GetINTEntryByName(nRow, "c4", &m_40);
        p2DA->GetINTEntryByName(nRow, "c5", &m_44);
        p2DA->GetINTEntryByName(nRow, "c6", &m_7c);
        if (m_7c < 0) {
            m_7c = 0;
        } else if (m_7c > 9) {
            m_7c = 9;
        }
        p2DA->GetINTEntryByName(nRow, "c7", &m_78);
        bLoaded = 1;
    }

    if (!bLoaded) {
        m_30 = m_pCreature->m_4fc;
        m_34 = m_pCreature->m_500;
        m_38 = m_pCreature->m_504;
        m_3c = m_pCreature->m_508;
        m_40 = m_pCreature->m_50c;
        m_44 = m_pCreature->m_510;
        m_7c = m_pCreature->m_4f0;
        m_78 = m_pCreature->m_4f4;
    }

    NormalizeWeights(6, &m_30);
    *m_80 = 0;

    int32_t nDiff = g_pAppManager->m_pB8->m_nDifficulty;
    C2DAHolder* pHolder = g_p2DAHolder;
    int32_t nMod = 0;
    pHolder->m_pMgr->Get2DA(0x5d)->GetINTEntry(nDiff, 9, &nMod);
    m_7c += nMod;
    m_7c = (m_7c < 9) ? m_7c : 9;
    m_7c = (m_7c > 0) ? m_7c : 0;
}
