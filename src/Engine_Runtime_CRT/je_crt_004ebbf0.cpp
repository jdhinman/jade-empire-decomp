// Function: je_crt_004ebbf0
// Address:  0x004ebbf0 (992 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:42:43.535Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ebbf0
/*
 * Notes:
 * CPartyManager::InitializeFollowers (VA 0x004EBBF0, 992 bytes, Engine_Runtime_CRT.cpp) initializes all 13 follower table slots (m_arrFollowers[0..12] at offsets +0xA28..+0x1143, stride 0x8C = 140 bytes per CFollowerSlot) from the game's 2DA tables and resets the active follower selection state.
 * 
 * Parameters and key structures:
 * - __thiscall on CPartyManager (this in ECX, saved at [esp+0x18] while ESI iterates &m_arrFollowers[i].m_nAvailStateB starting at this+0xA3C with stride 0x8C).
 * - CFollowerSlot (0x8C bytes): m_sName (+0x00, CExoStringLocal), m_bFlag0C/0D (+0x0C/+0x0D), m_nAvailStateA/B (+0x10/+0x14), m_bFlag18 (+0x18), m_sTag (+0x1C), m_nVal28 (+0x28), m_nCol2 (+0x2C), m_nCol9 (+0x30), m_nVal34/38/3C (+0x34..0x3C), m_nObjectId (+0x40), m_resPortrait (+0x44, 16-byte CResRefLocal), m_nVal54 (+0x54), m_nDescStrRef (+0x58), m_nVal5C (+0x5C), m_bFlag60 (+0x60), m_nVal64 (+0x64), m_sSelSound (+0x68, CExoStringLocal), m_nLeftPartyStrRef (+0x74), m_nKidnapedStrRef (+0x78), m_nDefeatedStrRef (+0x7C), m_nVal80/84/88 (+0x80..0x88).
 * - Tail fields on CPartyManager: m_nActiveFollower at +0x1144 (set to 0xFF) and m_nFollowerCount at +0x1170 (set to 0).
 * 
 * Algorithm and side effects:
 * 1. Fetches 2DA 0x54 (followers/party table) into EBP via (*g_ppRules)->Get2DA(0x54) and reads row 0 column "AVAILABLE" from checked 2DA index 0x3E into nDefaultState.
 * 2. For i = 0..12: resets availability states, flags, tag (""), and loads display name via GetFollowerName(i) (0x004E6910); reads columns 2 and 9 from 2DA 0x54 via ReadPartyTableInt; sets m_nObjectId to g_nInvalidObjectId (0x0075B394); reads "Portrait" into m_resPortrait via CResRefLocal::operator=(const CExoStringLocal&) (0x006550E0); reads "DescStrRef", "Henchman" (formatted as "sel_%s" via LowerCase() + variadic CExoStringLocal::Format at 0x00653FC0), "LeftPartyStrRef", "KidnapedStrRef", and "DefeatedStrRef".
 * 3. Resets m_nActiveFollower = 0xFF and m_nFollowerCount = 0.
 * 
 * Compiler codegen details:
 * - SEH frame (sub esp, 0x9C) with 11 unwind states (0x00..0x0A) managing sPortrait, sHenchman, and per-column CExoStringLocal temporaries.
 * - Inline ReadPartyTableInt evaluates nVal = 0 before push 0x54 (mov [esp+0x10], ebx) and evaluates Get2DA(0x54) before GetInt arguments. Passing LowerCase() by value to variadic Format emits an inline 12-byte copy (sub esp, 0xC + 3 dword moves) with add esp, 0x14 cleanup.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    CExoStringLocal& operator=(const char* szStr);
    CExoStringLocal LowerCase() const;
    void Format(const char* szFmt, ...);
};

class CResRefLocal {
public:
    char m_resRef[16];
    CResRefLocal operator=(const CExoStringLocal& s);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBaseLocal {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBaseLocal* g_pExoBase;

class C2DA {
public:
    int GetString(int nRow, const CExoStringLocal& sCol, CExoStringLocal* pOut);
    int GetInt(int nRow, int nCol, int* pOut);
    int GetIntByName(int nRow, const CExoStringLocal& sCol, int* pOut);
};

class CRules {
public:
    int m_nPad00;
    int m_n2DACount;
    int m_n2DAAlloc;
    C2DA** m_pp2DAs;

    C2DA* GetIndexed2DA(int nIdx) {
        if (nIdx < 0 || nIdx >= m_n2DACount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pp2DAs[nIdx];
    }

    C2DA* Get2DA(int nId);
};

extern CRules** g_ppRules;
extern unsigned int g_nInvalidObjectId;

struct CFollowerSlot {
    CExoStringLocal m_sName;
    unsigned char m_bFlag0C;
    unsigned char m_bFlag0D;
    unsigned char m_pad0E[2];
    int m_nAvailStateA;
    int m_nAvailStateB;
    unsigned char m_bFlag18;
    unsigned char m_pad19[3];
    CExoStringLocal m_sTag;
    int m_nVal28;
    int m_nCol2;
    int m_nCol9;
    int m_nVal34;
    int m_nVal38;
    int m_nVal3C;
    unsigned int m_nObjectId;
    CResRefLocal m_resPortrait;
    int m_nVal54;
    int m_nDescStrRef;
    int m_nVal5C;
    unsigned char m_bFlag60;
    unsigned char m_pad61[3];
    int m_nVal64;
    CExoStringLocal m_sSelSound;
    int m_nLeftPartyStrRef;
    int m_nKidnapedStrRef;
    int m_nDefeatedStrRef;
    int m_nVal80;
    int m_nVal84;
    int m_nVal88;
};

class CPartyManager {
public:
    int m_nPad00[650];
    CFollowerSlot m_arrFollowers[13];
    unsigned char m_nActiveFollower;
    unsigned char m_pad1145[3];
    int m_nPad1148[10];
    int m_nFollowerCount;

    CExoStringLocal GetFollowerName(int nIdx);

    int ReadPartyTableInt(int nRow, int nCol) {
        int nVal = 0;
        C2DA* p2DA = (*g_ppRules)->Get2DA(0x54);
        p2DA->GetInt(nRow, nCol, &nVal);
        return nVal;
    }

    void InitializeFollowers();
};

void CPartyManager::InitializeFollowers() {
    C2DA* pParty2DA = (*g_ppRules)->Get2DA(0x54);
    CExoStringLocal sPortrait;

    int nDefaultState;
    (*g_ppRules)->GetIndexed2DA(0x3e)->GetIntByName(0, "AVAILABLE", &nDefaultState);

    for (int i = 0; i < 13; i++) {
        m_arrFollowers[i].m_nAvailStateA = nDefaultState;
        m_arrFollowers[i].m_nAvailStateB = nDefaultState;
        m_arrFollowers[i].m_bFlag18 = 0;
        m_arrFollowers[i].m_bFlag0C = 0;
        m_arrFollowers[i].m_bFlag0D = 0;
        m_arrFollowers[i].m_sTag = "";
        m_arrFollowers[i].m_sName = GetFollowerName(i);
        m_arrFollowers[i].m_nVal28 = 0;

        m_arrFollowers[i].m_nCol2 = ReadPartyTableInt(i, 2);
        m_arrFollowers[i].m_nCol9 = ReadPartyTableInt(i, 9);

        m_arrFollowers[i].m_nVal34 = 0;
        m_arrFollowers[i].m_nVal38 = 0;
        m_arrFollowers[i].m_nVal3C = 0;
        m_arrFollowers[i].m_nObjectId = g_nInvalidObjectId;
        m_arrFollowers[i].m_nVal54 = 0;
        m_arrFollowers[i].m_bFlag60 = 0;
        m_arrFollowers[i].m_nVal88 = -1;

        pParty2DA->GetString(i, "Portrait", &sPortrait);
        m_arrFollowers[i].m_resPortrait = sPortrait;

        int nDescStrRef;
        pParty2DA->GetIntByName(i, "DescStrRef", &nDescStrRef);
        m_arrFollowers[i].m_nDescStrRef = nDescStrRef;

        m_arrFollowers[i].m_nVal5C = -1;
        m_arrFollowers[i].m_nVal64 = 0;

        CExoStringLocal sHenchman;
        pParty2DA->GetString(i, "Henchman", &sHenchman);
        m_arrFollowers[i].m_sSelSound.Format("sel_%s", sHenchman.LowerCase());

        int nStrRef;
        pParty2DA->GetIntByName(i, "LeftPartyStrRef", &nStrRef);
        m_arrFollowers[i].m_nLeftPartyStrRef = nStrRef;

        pParty2DA->GetIntByName(i, "KidnapedStrRef", &nStrRef);
        m_arrFollowers[i].m_nKidnapedStrRef = nStrRef;

        pParty2DA->GetIntByName(i, "DefeatedStrRef", &nStrRef);
        m_arrFollowers[i].m_nDefeatedStrRef = nStrRef;

        m_arrFollowers[i].m_nVal80 = 0;
        m_arrFollowers[i].m_nVal84 = 0;
    }

    m_nActiveFollower = 0xff;
    m_nFollowerCount = 0;
}
