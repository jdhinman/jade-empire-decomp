// Function: je_render_005eeac0
// Address:  0x005eeac0 (1615 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T19:03:39.746Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eeac0
/*
 * Notes:
 * Constructor for the Aurora D3D9 renderer scene object (CAurScene::CAurScene(const char* szName), 0x4c0 bytes) in Jade Empire: Special Edition. Constructs embedded member containers including five CExoString slots (+0x048..+0x083), two CExoString slots (+0x408..+0x41f), the root CSceneGraph (+0x084), six dynamic pointer lists (+0x004, +0x03c, +0x458, +0x464, +0x48c, +0x4a0), and the scene event sink (+0x010). Deduplicates the scene name into m_3c1 by appending an incrementing numeric suffix while a colliding scene or object name exists. Allocates and attaches the default camera node (+0x0c8, 0xdc bytes) with a unique generated name, registers the scene with the global CSceneMgr (+0x448), allocates two renderer sub-systems (+0x440 of 0xc0 bytes and +0x444 of 0x874 bytes), initializes light/effect groups (+0x470, +0x474) and three default textures (+0x02c..+0x034), and appends itself to the global scene list (doubling capacity from 8). Initializes default fog, lighting, shadow, and bounding-box parameters (bounds [-1e6, 1e6], clip/fade ranges 5.0f/40.0f/0.1f, ambient/diffuse vectors, and shader parameters at +0x320..+0x3bc), then reads three boolean graphics INI flags. Modders tuning scene fog, lighting defaults, or renderer INI options can override these fields or INI keys.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" int __cdecl sprintf(char* buf, const char* fmt, ...);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
};

struct CSimpleList {
    void* m_pData;
    int32_t m_nLen;
    int32_t m_nCap;

    CSimpleList() { m_nLen = 0; m_nCap = 0; m_pData = 0; }
    ~CSimpleList();
};

struct CSceneListGlobal {
    void** m_pData;
    int32_t m_nLen;
    int32_t m_nCap;
    void Allocate(int32_t nNewCap);
    __forceinline void Add(void* p) {
        if (m_nLen == m_nCap) {
            Allocate(m_nCap != 0 ? m_nCap * 2 : 8);
        }
        m_pData[m_nLen++] = p;
    }
};

extern CSceneListGlobal g_sceneList;

struct CSceneBase {
    CSimpleList m_04;
    virtual ~CSceneBase();
};

struct CSceneEventSink {
    int32_t m_04;
    uint8_t m_08;
    uint8_t m_pad[3];

    CSceneEventSink() : m_04(0), m_08(0) {}
    ~CSceneEventSink() {}
    virtual void P00();
    virtual void P04();
    virtual void P08();
    virtual void P0c();
    virtual void P10();
    virtual void P14();
    virtual void SetOwner(void* pOwner);
};

struct CSceneGraph {
    uint8_t m_data[0x44];
    CSceneGraph(const char* szName);
    ~CSceneGraph();
    void Register(void* pScene, int32_t a, int32_t b);
};

struct CCameraNode {
    uint8_t m_data[0xdc];
    CCameraNode(const char* szName);
    void AttachTo(CSceneGraph* pGraph);
};

struct CSceneSubA {
    uint8_t m_data[0xc0];
    CSceneSubA();
};

struct CSceneSubB {
    uint8_t m_data[0x874];
    CSceneSubB();
};

struct CVec3 {
    float x, y, z;
    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct CSceneMgr {
    virtual void P00();
    virtual void RegisterScene(void* pScene);
};

extern int32_t __cdecl FindSceneByName(const char* szName);
extern int32_t __cdecl FindOtherByName(const char* szName);
extern CSceneMgr* __cdecl GetSceneMgr();
extern void* __cdecl CreateLightGroup();
extern void* __cdecl CreateEffectGroup(const char* szName);
extern void* __cdecl GetTexture(const char* szName);
extern int32_t __cdecl ReadIniInt(const char* sec, const char* key, int32_t def, int32_t a, int32_t b);

extern int32_t g_nNextCamId;
extern int32_t g_bIniFlag1;
extern int32_t g_bIniFlag2;
extern int32_t g_bIniFlag3;

struct CAurScene : CSceneBase {
    CSceneEventSink m_010;
    uint8_t m_01c;
    uint8_t m_01d;
    uint8_t m_pad1e[2];
    int32_t m_020;
    float m_024;
    int32_t m_028;
    void* m_02c;
    void* m_030;
    void* m_034;
    int32_t m_038;
    CSimpleList m_03c;
    CExoString m_048[5];
    CSceneGraph m_084;
    CCameraNode* m_0c8;
    uint8_t m_pad0cc[0x320 - 0xcc];
    int32_t m_320;
    int32_t m_324;
    int32_t m_328;
    int32_t m_32c;
    int32_t m_330;
    float m_334;
    int32_t m_338;
    int32_t m_33c;
    float m_340;
    float m_344;
    float m_348;
    float m_34c;
    float m_350;
    float m_354;
    float m_358;
    float m_35c;
    float m_360;
    float m_364;
    float m_368;
    float m_36c;
    float m_370;
    float m_374;
    int32_t m_378;
    float m_37c;
    float m_380;
    int32_t m_384;
    float m_388;
    float m_38c;
    float m_390;
    CVec3 m_394;
    CVec3 m_3a0;
    uint8_t m_3ac;
    uint8_t m_3ad;
    uint8_t m_pad3ae[2];
    int32_t m_3b0;
    int32_t m_3b4;
    int32_t m_3b8;
    int32_t m_3bc;
    uint8_t m_3c0;
    char m_3c1[0x43];
    int32_t m_404;
    CExoString m_408[2];
    int32_t m_420;
    float m_424;
    float m_428;
    int32_t m_42c;
    float m_430;
    CVec3 m_434;
    CSceneSubA* m_440;
    CSceneSubB* m_444;
    CSceneMgr* m_448;
    CVec3 m_44c;
    CSimpleList m_458;
    CSimpleList m_464;
    void* m_470;
    void* m_474;
    CVec3 m_478;
    int32_t m_484;
    int32_t m_488;
    CSimpleList m_48c;
    int32_t m_498;
    int32_t m_49c;
    CSimpleList m_4a0;
    uint8_t m_4ac;
    uint8_t m_pad4ad[3];
    float m_4b0;
    float m_4b4;
    int32_t m_4b8;
    int32_t m_4bc;

    CAurScene(const char* szName);
    virtual ~CAurScene();
};

CAurScene::CAurScene(const char* szName)
    : m_084("root")
{
    m_010.SetOwner(this);
    m_3c1[0] = 0;

    if (szName != 0) {
        char szBuf[64];
        sprintf(szBuf, "%s", szName);
        int32_t nSuffix = 0;
        while (FindSceneByName(szBuf) != 0 || FindOtherByName(szBuf) != 0) {
            ++nSuffix;
            sprintf(szBuf, "%s_%d", szName, nSuffix);
        }
        char* dst = m_3c1;
        const char* src = szBuf;
        do {
            *dst++ = *src;
        } while (*src++ != 0);
    }

    m_4b0 = 1.0f;
    m_4b4 = 1.0f;

    char szCam[32];
    sprintf(szCam, "cam_%d", g_nNextCamId);
    ++g_nNextCamId;

    m_0c8 = new CCameraNode(szCam);
    m_0c8->AttachTo(&m_084);

    m_44c = CVec3(0.0f, 0.0f, 0.0f);
    m_420 = 0;
    m_42c = 0;
    m_434 = CVec3(1.0f, 1.0f, 1.0f);
    m_424 = 5.0f;
    m_428 = 40.0f;
    m_430 = 0.1f;
    m_404 = 0;

    m_448 = GetSceneMgr();
    m_448->RegisterScene(this);

    m_440 = new CSceneSubA();
    m_444 = new CSceneSubB();

    m_470 = CreateLightGroup();
    m_474 = CreateEffectGroup("fx");
    m_4ac = 1;
    m_484 = 0;
    m_3ad = 0;

    g_sceneList.Add(this);

    m_01c = 1;
    m_01d = 0;
    m_020 = 0;
    m_024 = 1.0f;
    m_084.Register(this, 1, 3);

    m_498 = 0;
    m_02c = GetTexture("t0");
    m_030 = GetTexture("t1");
    m_034 = GetTexture("t2");

    m_334 = 0.2f;
    m_340 = 0.2f;
    m_348 = 0.4f;
    m_34c = 0.4f;
    m_354 = 0.4f;
    m_38c = 0.25f;
    m_358 = -0.7f;
    m_350 = 0.25f;
    m_368 = -0.7f;
    m_394 = CVec3(-1000000.0f, -1000000.0f, -1000000.0f);

    m_378 = 0;
    m_3ac = 0;
    m_320 = 0;
    m_324 = 0;
    m_328 = 0;
    m_32c = 0;
    m_330 = 0;
    m_338 = 0;
    m_33c = 0;
    m_344 = 0.15f;
    m_35c = -0.8f;
    m_360 = 0.1f;
    m_364 = -0.25f;
    m_36c = 0.1f;
    m_37c = 20.0f;
    m_380 = 40.0f;
    m_384 = 0;
    m_388 = 1.0f;
    m_370 = 0.8f;
    m_374 = 0.7f;
    m_390 = 0.3f;
    m_3a0 = CVec3(1000000.0f, 1000000.0f, 1000000.0f);
    m_3b0 = 0x82;
    m_3b4 = 0x28;
    m_3b8 = 0;
    m_3bc = 0;
    m_3c0 = 1;
    m_4b8 = 0;
    m_4bc = 0;
    m_028 = 0;
    m_49c = 0xf;

    g_bIniFlag1 = (ReadIniInt("s", "k1", 1, 0, 0) != 0);
    g_bIniFlag2 = (ReadIniInt("s", "k2", 1, 0, 0) != 0);
    g_bIniFlag3 = (ReadIniInt("s", "k3", 1, 0, 0) != 0);
}
