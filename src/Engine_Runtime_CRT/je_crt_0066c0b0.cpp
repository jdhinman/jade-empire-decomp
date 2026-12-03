// Function: je_crt_0066c0b0
// Address:  0x0066c0b0 (1780 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T18:41:01.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066c0b0
/*
 * Notes:
 * Constructor for the Jade Empire audio/sound manager subsystem (CSoundManager::CSoundManager, 0x478+ byte object). Zero-initializes the 128-entry channel slot table (+0x004..+0x203), constructs ten dynamic array containers (+0x204, +0x210, +0x220, +0x230, +0x23c, +0x248, +0x254, +0x344, +0x44c, +0x458) and three nested audio controller sub-objects (+0x350, +0x3d0, +0x468). Resets default gain and attenuation parameters (volumes 1.0f at +0x290/+0x29c/+0x2a0, fade/rolloff values 0.1f at +0x320..+0x328 and 0.3f at +0x330, millibel limits -1000 at +0x32c and -1500 at +0x33c, timing constants 3300 at +0x2f2 and 500 at +0x2e0), clears five active resource lists, and reads Sound Options INI flags (EnableAudio and ForceSoftware). Initializes the audio hardware backend and COM via CoInitialize(0); if either fails, returns early with the manager uninitialized. Otherwise sets the master volume to 0.9f, sets up audio channels, publishes the global CSoundManager singleton pointer, allocates and initializes the primary streaming channel (+0x2c0, 0x24 bytes), and preloads ten core sound banks (two with flag 0 and eight with flag 1). Modders adding new core sound banks or overriding INI audio defaults can hook the bank loader calls or adjust Sound Options INI keys.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" void __cdecl free(void* p);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoString(const char* sz);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

struct CSimpleArray {
    int32_t m_nLen;
    int32_t m_nCap;
    void* m_pData;

    CSimpleArray() : m_nLen(0), m_nCap(0), m_pData(0) {}
    ~CSimpleArray();

    void Clear() {
        if (m_pData != 0) {
            free(m_pData);
            m_pData = 0;
            m_nCap = 0;
        }
        m_nLen = 0;
    }
};

struct CZeroSlots {
    uint32_t m_slots[0x80];
    CZeroSlots() {
        for (int i = 0; i < 0x80; ++i) m_slots[i] = 0;
    }
};

struct CSubAudioA {
    uint8_t m_data[0x5c];
    CSubAudioA();
    ~CSubAudioA();
    void Reset();
};

struct CSubAudioB {
    uint8_t m_data[0x10];
    CSubAudioB();
    ~CSubAudioB();
};

struct CSoundStream {
    uint8_t m_pad0[0x0c];
    CExoString m_sName;
    uint8_t m_pad1[0x0c];

    CSoundStream();
    void Init(int32_t a, CExoString* pName, int32_t b);
};

extern int32_t __cdecl ReadIniInt(const char* szSec, const char* szKey, int32_t nDef, int32_t a, int32_t b);
extern void __cdecl SetAudioMode(int32_t nMode);
extern void __cdecl SetVolumeMode(void* pDev, int32_t nMode);
extern int32_t (__stdcall *g_pfnCoInit)(void* pReserved);
extern uint8_t g_bAudioEnabled;
extern uint8_t g_bForceSoftware;
extern void* g_pAudioDevice;
struct CSoundManager;
extern CSoundManager* g_pSoundManager;

struct CSoundManager {
    int32_t m_000;
    CZeroSlots m_004;
    CSimpleArray m_204;
    CSimpleArray m_210;
    uint8_t m_21c;
    uint8_t m_pad21d[3];
    CSimpleArray m_220;
    int32_t m_22c;
    CSimpleArray m_230;
    CSimpleArray m_23c;
    CSimpleArray m_248;
    CSimpleArray m_254;
    int32_t m_260;
    int32_t m_264;
    int32_t m_268;
    int32_t m_26c;
    int32_t m_270;
    int32_t m_274;
    int32_t m_278;
    int32_t m_27c;
    int32_t m_280;
    int32_t m_284;
    int32_t m_288;
    int32_t m_28c;
    float m_290;
    int32_t m_294;
    int32_t m_298;
    float m_29c;
    float m_2a0;
    int32_t m_2a4;
    uint16_t m_2a8;
    uint16_t m_2aa;
    int32_t m_2ac;
    int32_t m_2b0;
    int32_t m_2b4;
    int32_t m_2b8;
    int32_t m_2bc;
    CSoundStream* m_2c0;
    int32_t m_2c4;
    int32_t m_2c8;
    int32_t m_2cc;
    int32_t m_2d0;
    int32_t m_2d4;
    int32_t m_2d8;
    int32_t m_2dc;
    int32_t m_2e0;
    int32_t m_2e4;
    int32_t m_2e8;
    int32_t m_2ec;
    uint16_t m_2f0;
    uint16_t m_2f2;
    int32_t m_2f4;
    int32_t m_2f8;
    int32_t m_2fc;
    int32_t m_300;
    int32_t m_304;
    int32_t m_308;
    int32_t m_30c;
    int32_t m_310;
    int32_t m_314;
    int32_t m_318;
    int32_t m_31c;
    float m_320;
    float m_324;
    float m_328;
    int32_t m_32c;
    float m_330;
    int32_t m_334;
    int32_t m_338;
    int32_t m_33c;
    int32_t m_340;
    CSimpleArray m_344;
    CSubAudioA m_350;
    int32_t m_3ac;
    int32_t m_3b0;
    int32_t m_3b4;
    uint8_t m_3b8;
    uint8_t m_pad3b9[3];
    int32_t m_3bc;
    int32_t m_3c0;
    uint8_t m_3c4;
    uint8_t m_pad3c5[3];
    int32_t m_3c8;
    int32_t m_3cc;
    CSubAudioA m_3d0;
    int32_t m_42c;
    int32_t m_430;
    int32_t m_434;
    int32_t m_438;
    int32_t m_43c;
    int32_t m_440;
    int32_t m_444;
    int32_t m_448;
    CSimpleArray m_44c;
    CSimpleArray m_458;
    int32_t m_464;
    CSubAudioB m_468;

    CSoundManager();
    int32_t InitDevice();
    void SetMasterVolume(float fVol);
    void SetupChannels();
    void LoadBank(CExoString* pName, int32_t bFlag);
};

CSoundManager::CSoundManager()
    : m_268(0), m_26c(0), m_270(0), m_274(0), m_278(0), m_27c(0), m_280(0), m_284(0), m_288(0)
{
    m_260 = 0;
    m_290 = 1.0f;
    m_29c = 1.0f;
    m_2a0 = 1.0f;
    m_21c = 1;

    m_210.Clear();
    m_220.Clear();
    m_230.Clear();
    m_23c.Clear();
    m_248.Clear();

    m_350.Reset();
    m_3d0.Reset();

    m_3ac = -1;
    m_3b0 = -1;
    m_3b4 = 0;
    m_3b8 = 0;
    m_3bc = 0;
    m_3c0 = 0;
    m_3c4 = 0;
    m_3c8 = 0;
    m_3cc = 0;

    g_bAudioEnabled = (ReadIniInt("Sound Options", "EnableAudio", 1, 0, 1) != 0);

    m_2aa = 0;
    m_2a8 = 0;
    m_30c = 0;
    m_2b0 = 0;
    m_2b8 = 0;
    m_2bc = 0;
    m_2c0 = 0;
    m_2c4 = 0;
    m_2c8 = 0;
    m_440 = 0;
    m_444 = 0;
    m_448 = 0;
    m_314 = -1;
    m_2f0 = 0;
    m_2f2 = 0xce4;
    m_28c = 0;
    m_2ac = 0;
    m_2fc = 0;
    m_300 = 0;
    m_304 = 0;
    m_308 = 1;
    m_310 = 0;
    m_2dc = 0;
    m_2d8 = 0;
    m_2cc = 0;
    m_2d0 = 0;
    m_2d4 = 0;
    m_2e0 = 0x1f4;
    m_2e4 = 0;
    m_320 = 0.1f;
    m_324 = 0.1f;
    m_328 = 0.1f;
    m_32c = -1000;
    m_330 = 0.3f;
    m_334 = 0;
    m_338 = 0;
    m_33c = -1500;
    m_318 = 0;
    m_31c = 0;
    m_464 = -1;
    m_000 = 1;
    m_340 = 0;
    m_42c = 0;
    m_438 = 0;
    m_43c = 0;
    m_430 = 0;

    if (!InitDevice()) {
        return;
    }

    if (g_pfnCoInit(0) < 0) {
        return;
    }

    if (ReadIniInt("Sound Options", "ForceSoftware", 0, 0, 1) != 0) {
        g_bForceSoftware = 1;
        SetAudioMode(1);
    }

    SetVolumeMode(g_pAudioDevice, 1);
    SetMasterVolume(0.9f);

    m_22c = 0;
    for (int i = 0; i < 0x80; ++i) {
        m_004.m_slots[i] = 0;
    }

    SetupChannels();

    m_260 = 1;
    g_pSoundManager = this;

    m_2c0 = new CSoundStream();
    if (m_2c0 != 0) {
        {
            CExoString s("stream");
            CSoundStream* pStream = m_2c0;
            pStream->m_sName = s;
        }
        {
            CExoString s("init");
            m_2c0->Init(0, &s, 0);
        }
    }

    { CExoString s("b0"); LoadBank(&s, 0); }
    { CExoString s("b1"); LoadBank(&s, 0); }
    { CExoString s("b2"); LoadBank(&s, 1); }
    { CExoString s("b3"); LoadBank(&s, 1); }
    { CExoString s("b4"); LoadBank(&s, 1); }
    { CExoString s("b5"); LoadBank(&s, 1); }
    { CExoString s("b6"); LoadBank(&s, 1); }
    { CExoString s("b7"); LoadBank(&s, 1); }
    { CExoString s("b8"); LoadBank(&s, 1); }
    { CExoString s("b9"); LoadBank(&s, 1); }

    if (m_444 > 0) {
        m_448 = 0;
        m_310 = 0;
    }
}
