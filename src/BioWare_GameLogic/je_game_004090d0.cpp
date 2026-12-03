// Function: je_game_004090d0
// Address:  0x004090d0 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:03:23.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004090d0
/*
 * Notes:
 * CApp::InitPlayerAudio lazily initializes the active player's 0xa4-byte audio component at offset +0x7ec and an application-level 4-byte helper object at +0xeb98. It first retrieves the active player from m_pMgrA0 (+0xa0). When a player exists, if pPlayer->m_pAudio7EC (+0x7ec) is null, it allocates a new 0xa4-byte CAudioA4(&pPlayer->m_val08, arg0) under EH state 0, deletes any previous pointer at +0x7ec, and stores the new instance before enabling it via Enable(1). Independently, if CApp::m_pObjEB98 (+0xeb98) is null, it allocates a 4-byte CObj4(2) under EH state 1 and stores it. Modders hooking player audio setup or inspecting CApp singletons can locate the audio component at player+0x7ec and the helper at app+0xeb98.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CAudioA4 {
public:
    uint8_t m_pad[0xa4];
    CAudioA4(uint32_t* pId, uint32_t arg);
    void Enable(int32_t flag);
};

class CObj4 {
public:
    uint32_t m_val;
    CObj4(int32_t mode);
};

class CPlayer {
public:
    uint32_t m_pad00[2];
    uint32_t m_val08;
    uint8_t m_pad0C[0x7e0];
    CAudioA4* m_pAudio7EC;
};

class CMgrA0 {
public:
    CPlayer* GetPlayer();
};

class CApp {
public:
    uint8_t m_pad00[0xa0];
    CMgrA0* m_pMgrA0;
    uint8_t m_padA4[0xeaf4];
    CObj4* m_pObjEB98;

    void InitPlayerAudio(uint32_t arg0);
};

void CApp::InitPlayerAudio(uint32_t arg0) {
    CPlayer* pPlayer = m_pMgrA0->GetPlayer();
    if (pPlayer != 0) {
        if (pPlayer->m_pAudio7EC == 0) {
            CAudioA4* pNew = new CAudioA4(&pPlayer->m_val08, arg0);
            delete pPlayer->m_pAudio7EC;
            pPlayer->m_pAudio7EC = pNew;
        }
        pPlayer->m_pAudio7EC->Enable(1);
    }
    if (m_pObjEB98 == 0) {
        m_pObjEB98 = new CObj4(2);
    }
}
