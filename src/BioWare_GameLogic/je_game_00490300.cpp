// Function: je_game_00490300
// Address:  0x00490300 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:49:16.860Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490300
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandPlaySoundAtPosition implements the NWScript command handler that plays a named sound effect at a 3D world position. It default-constructs a 12-byte CExoString sSound (under EH state 0) and zero-initializes a 12-byte CVector vPos, fetches CVirtualMachine from g_pApp->m_pVM (+0x9c), and sequentially pops the sound ResRef string via StackPopString(&sSound) and the 3D position via StackPopVector(&vPos), returning -100 (0xffffff9c, stack underflow error) if either pop fails. On success, it passes (sSound, vPos, -1) to g_pAudioMgr->PlaySoundAtPos (passing vPos by value on the stack), unwinds sSound, and returns 0. Modders customizing scripted 3D audio playback can hook this handler to redirect sound names or override spatial coordinates.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

class CVector {
public:
    float x, y, z;
    CVector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pVal);
    int32_t StackPopVector(CVector* pVal);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

class CAudioMgr {
public:
    void PlaySoundAtPos(const CExoString& sSound, CVector vPos, int32_t nFlag);
};

extern CApp* g_pApp;
extern CAudioMgr* g_pAudioMgr;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandPlaySoundAtPosition(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPlaySoundAtPosition(int32_t nCommandId, int32_t nParameters) {
    CExoString sSound;
    CVector vPos;
    CVirtualMachine* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopString(&sSound)) {
        return -100;
    }
    if (!pVM->StackPopVector(&vPos)) {
        return -100;
    }
    g_pAudioMgr->PlaySoundAtPos(sSound, vPos, -1);
    return 0;
}
