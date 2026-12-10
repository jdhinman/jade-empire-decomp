// Function: je_crt_004b95e0
// Address:  0x004b95e0 (3050 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:42.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b95e0
/*
 * Notes:
 * PlayCreatureSwingSound (VA 0x004b95e0, 3,050 B, Engine_Runtime_CRT.cpp) is a combat audio callback (__cdecl) that resolves and plays weapon or martial-arts swing sound effects for a creature based on swing type index.
 * 
 * Parameters & structures:
 * - Arg 0/1 (int nEventType, int nSubType): unused callback header arguments (8 bytes).
 * - Arg 2 (CCreature* pCreature): combatant whose embedded CSoundEmitter at offset +0x1f8 plays the resolved sound, and whose weapon style 2DA row is queried via GetWeaponStyleRow().
 * - Arg 3 (int nSwingType): swing sound index in [0, 28] (0x1d entries).
 * - Global g_pClientExoApp (+0x468 CSoundThrottle): rate-limits channel 2 swing audio via CanPlay(2, pCreature) and MarkPlayed(2).
 * - Global g_pRulesHolder (+0x00 CGameRules*): provides the weapon style C2DA table via GetWeaponStyle2DA().
 * 
 * Algorithm & behavior:
 * First checks g_pClientExoApp->m_SoundThrottle.CanPlay(2, pCreature) and returns early if throttled. Initializes a stack-local 29x32 character table (928 bytes, protected by /GS security cookie) mapping swing indices 0..28 to sound ResRefs (cb_sw_unarmed1..5, cb_sw_smallsword1..3, cb_sw_largesword1..3, cb_sw_pole1..3, cb_sw_smallblunt1..3, cb_sw_largeblunt1..3, repeated blunt placeholders for 20..25, and cb_sw_golemjade1..3 for 26..28). For valid indices < 29:
 * - If nSwingType is in [23, 25] (weapon-style-driven swings), queries column "SwingSound" from the creature's weapon style 2DA row into sSound, appends the 1-based suffix CExoString(nSwingType - 22) ("1", "2", or "3"), plays it on pCreature->m_SoundEmitter with channel -1, and marks throttle channel 2.
 * - Otherwise constructs CExoString(szSwingSounds[nSwingType]), plays it on pCreature->m_SoundEmitter with channel -1, and marks throttle channel 2.
 * 
 * Modding notes & codegen:
 * Modders adding custom weapon swing SFX can edit the "SwingSound" column in the weapon styles 2DA for swing indices 23..25 without patching code. Declaring the 29x32 char table on the stack plus scoped sCol("SwingSound") and pRules locals reproduces the exact 0x3d4 frame, /GS cookie placement, 5-state SEH table, and all 518 instructions.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;
    CExoString();
    CExoString(const char* szText);
    CExoString(int nValue);
    ~CExoString();
    CExoString operator+(const CExoString& other);
    CExoString& operator=(const CExoString& other);
};

struct C2DA {
    void GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
};

struct CGameRules {
    C2DA* GetWeaponStyle2DA();
};

struct CGameRulesHolder {
    CGameRules* m_pRules;
};

struct CSoundEmitter {
    void PlaySound(const CExoString& sSoundName, int nChannel);
};

struct CCreature {
    unsigned char m_pad00[0x1f8];
    CSoundEmitter m_SoundEmitter; // 0x1f8

    int GetWeaponStyleRow();
};

struct CSoundThrottle {
    int CanPlay(int nType, CCreature* pCreature);
    void MarkPlayed(int nType);
};

struct CClientExoApp {
    unsigned char m_pad00[0x468];
    CSoundThrottle m_SoundThrottle; // 0x468
};

extern CClientExoApp* g_pClientExoApp;
extern CGameRulesHolder* g_pRulesHolder;

void PlayCreatureSwingSound(int nEventType, int nSubType, CCreature* pCreature, int nSwingType) {
    if (!g_pClientExoApp->m_SoundThrottle.CanPlay(2, pCreature)) {
        return;
    }

    char szSwingSounds[29][32] = {
        "cb_sw_unarmed1",
        "cb_sw_unarmed2",
        "cb_sw_unarmed3",
        "cb_sw_unarmed4",
        "cb_sw_unarmed5",
        "cb_sw_smallsword1",
        "cb_sw_smallsword2",
        "cb_sw_smallsword3",
        "cb_sw_largesword1",
        "cb_sw_largesword2",
        "cb_sw_largesword3",
        "cb_sw_pole1",
        "cb_sw_pole2",
        "cb_sw_pole3",
        "cb_sw_smallblunt1",
        "cb_sw_smallblunt2",
        "cb_sw_smallblunt3",
        "cb_sw_largeblunt1",
        "cb_sw_largeblunt2",
        "cb_sw_largeblunt3",
        "cb_sw_smallblunt1",
        "cb_sw_smallblunt1",
        "cb_sw_smallblunt1",
        "cb_sw_largeblunt1",
        "cb_sw_largeblunt1",
        "cb_sw_largeblunt1",
        "cb_sw_golemjade1",
        "cb_sw_golemjade2",
        "cb_sw_golemjade3"
    };

    if (nSwingType < 29) {
        if (nSwingType < 23 || nSwingType > 25) {
            pCreature->m_SoundEmitter.PlaySound(CExoString(szSwingSounds[nSwingType]), -1);
            g_pClientExoApp->m_SoundThrottle.MarkPlayed(2);
        } else {
            CExoString sSound;
            {
                CExoString sCol("SwingSound");
                CGameRules* pRules = g_pRulesHolder->m_pRules;
                pRules->GetWeaponStyle2DA()->GetCExoStringEntry(pCreature->GetWeaponStyleRow(), sCol, &sSound);
            }
            sSound = sSound + CExoString(nSwingType - 22);
            pCreature->m_SoundEmitter.PlaySound(sSound, -1);
            g_pClientExoApp->m_SoundThrottle.MarkPlayed(2);
        }
    }
}
