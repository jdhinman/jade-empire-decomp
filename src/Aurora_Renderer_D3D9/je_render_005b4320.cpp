// Function: je_render_005b4320
// Address:  0x005b4320 (1809 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T20:58:49.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4320
/*
 * Notes:
 * CAurObject::CAurObject is the base constructor for Aurora D3D9 scene graph objects (models, emitters, lights, meshes). It initializes two polymorphic base subobjects (vptrs at +0x00 and +0x10), eleven CExoArrayList containers, four-element position (+0xB0) and identity-quaternion (+0xE0) transform arrays, and a CExoString at +0x19C. It stamps type/flag magic 0x40890000 at +0x14, increments global live/total object counters, and assigns a unique object name into the 32-byte m_szName buffer (+0x24): names shorter than 54 bytes are checked against reserved names and existing hash-table slots (case-insensitive via _stricmp), appending an incrementing numeric suffix on collision before copying up to 32 bytes. It then initializes scale/color vectors to (1,1,1), bounding box min/max (+0x1D0, +0x1DC) to (-1e10, +1e10), allocates a 0x1C-byte CSubData object (+0x208), and registers the instance in g_ObjectTable by name hash. Modders creating custom scene nodes or MDL parts should keep node names under 31 characters and avoid collisions with reserved engine names.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" {
    unsigned int __cdecl strlen(const char* s);
    int __cdecl _stricmp(const char* a, const char* b);
}

extern void __cdecl SafeStrCopy(char* dst, const char* src, int32_t nMax);
extern void __cdecl SafeSnprintf(char* dst, int32_t nMax, const char* fmt, ...);
extern int32_t __cdecl IsReservedName(const char* szName);
extern int32_t __cdecl HashObjectName(const char* szName);

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuat {
    float w, x, y, z;
    CQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
    CQuat(float fw, float fx, float fy, float fz) { w = fw; x = fx; y = fy; z = fz; }
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
};

struct CExoArrayList {
    uint32_t m_pData;
    uint32_t m_nCount;
    uint32_t m_nAlloc;
    CExoArrayList() { m_nCount = 0; m_nAlloc = 0; m_pData = 0; }
    ~CExoArrayList();
};

struct CExoArrayListInit {
    uint32_t m_pData;
    uint32_t m_nCount;
    uint32_t m_nAlloc;
    CExoArrayListInit(int32_t nInit) {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(nInit);
    }
    ~CExoArrayListInit();
    void Allocate(int32_t n);
};

struct CSubData {
    uint32_t m_data[0x1c / 4];
    CSubData();
};

struct CBase1 {
    uint32_t m_04;
    uint32_t m_08;
    uint32_t m_0c;
    CBase1() {
        m_08 = 0;
        m_0c = 0;
        m_04 = 0;
    }
    virtual ~CBase1();
};

struct CBase2 {
    CBase2() {}
    virtual ~CBase2();
};

struct CAurObject;

struct CAurObjectTable {
    void Register(CAurObject* const& pObj, int32_t nHash);
};

extern uint32_t g_nTotalObjects;
extern uint32_t g_nLiveObjects;
extern int32_t g_nObjectSlotCount;
extern CAurObject** g_ppObjectSlots;
extern CAurObjectTable g_ObjectTable;

struct CAurObject : CBase1, CBase2 {
    uint32_t m_14;
    uint32_t m_18;
    uint32_t m_1c;
    uint32_t m_20;
    char m_szName[0x20];
    uint32_t m_44;
    uint32_t m_48;
    uint32_t m_4c;
    CExoArrayListInit m_arr50;
    CExoArrayList m_arr5c;
    uint32_t m_68;
    uint32_t m_6c;
    uint32_t m_70;
    uint32_t m_74;
    CVector m_v78;
    CQuat m_q84;
    CVector m_v94;
    CQuat m_qa0;
    CVector m_aVecs[4];
    CQuat m_aQuats[4];
    int32_t m_120;
    uint32_t m_124;
    uint8_t m_128;
    uint8_t m_129;
    uint8_t m_pad12a[2];
    uint16_t m_12c;
    uint16_t m_12e;
    CVector m_v130;
    float m_13c;
    float m_140;
    float m_144;
    uint32_t m_148;
    CVector m_v14c;
    CExoArrayList m_arr158;
    CExoArrayList m_arr164;
    CExoArrayList m_arr170;
    CExoArrayList m_arr17c;
    CExoArrayList m_arr188;
    uint32_t m_194;
    uint32_t m_198;
    CExoString m_str19c;
    CVector m_v1a8;
    CVector m_v1b4;
    CQuat m_q1c0;
    CVector m_v1d0;
    CVector m_v1dc;
    float m_1e8;
    CVector m_v1ec;
    uint32_t m_1f8;
    uint32_t m_1fc;
    uint32_t m_200;
    uint32_t m_204;
    CSubData* m_pSub208;
    uint32_t m_20c;
    int32_t m_210;
    CExoArrayList m_arr214;
    CExoArrayList m_arr220;
    uint32_t m_22c;
    uint32_t m_230;
    uint32_t m_234;
    float m_238;
    float m_23c;
    CExoArrayList m_arr240;
    uint32_t m_24c;
    CVector m_v250;
    CVector m_v25c;
    CExoArrayList m_arr268;
    uint32_t m_274;
    float m_278;
    float m_27c;
    uint32_t m_280;
    float m_284;
    uint32_t m_288;
    uint32_t m_28c;
    uint32_t m_290;
    uint32_t m_294;
    uint32_t m_298;

    CAurObject(const char* szName);
    virtual ~CAurObject();
};

CAurObject::CAurObject(const char* szName)
    : m_arr50(0)
{
    m_14 = 0x40890000;
    g_nTotalObjects += 1;
    g_nLiveObjects += 1;
    m_szName[0] = '\0';

    if (szName != 0) {
        char szBuf[64];
        int32_t nSuffix = 0;
        if (strlen(szName) >= 0x36) {
            SafeStrCopy(szBuf, szName, 0x40);
        } else {
            SafeSnprintf(szBuf, 0x40, "%s", szName);
            for (;;) {
                if (!IsReservedName(szBuf)) {
                    int32_t nSlot = HashObjectName(szBuf);
                    if (nSlot >= g_nObjectSlotCount || _stricmp(g_ppObjectSlots[nSlot]->m_szName, szBuf) != 0 || g_ppObjectSlots[nSlot] == 0) {
                        break;
                    }
                }
                ++nSuffix;
                SafeSnprintf(szBuf, 0x40, "%s%d", szName, nSuffix);
            }
        }
        SafeStrCopy(m_szName, szBuf, 0x20);
    }

    m_v130 = CVector(1.0f, 1.0f, 1.0f);
    m_v1a8 = CVector(0.0f, 0.0f, 0.0f);
    m_v1b4 = CVector(1.0f, 1.0f, 1.0f);
    m_q1c0 = CQuat(1.0f, 0.0f, 0.0f, 0.0f);
    m_18 = 0;
    m_6c = 0;
    m_70 = 0;
    m_74 = 0;
    m_68 = 0;
    m_20c = 0;
    m_129 = 0;
    m_22c = 0;
    m_124 = 0;
    m_128 = 1;
    m_210 = -1;
    m_44 = 0;
    m_48 = 0;
    m_4c = 0;
    m_12c = 0;
    m_12e = 0;
    m_13c = 1.0f;
    m_140 = 1.0f;
    m_144 = 1.0f;
    m_148 = 0;
    m_194 = 0;
    m_198 = 0;
    m_1fc = 0;
    m_200 = 0;
    m_204 = 0;

    m_v1d0 = CVector(-1e10f, -1e10f, -1e10f);
    m_v1dc = CVector(1e10f, 1e10f, 1e10f);
    m_1e8 = 1.0f;
    m_v1ec = CVector(0.0f, 0.0f, 0.0f);
    m_v250 = CVector(0.0f, 0.0f, 0.0f);
    m_v25c = CVector(0.0f, 0.0f, 0.0f);
    m_230 = 0;
    m_234 = 0;
    m_274 = 0;
    m_1c = 0;
    m_238 = 1.0f;
    m_23c = 1.0f;
    m_20 = 0;

    m_pSub208 = new CSubData();

    m_278 = 1.0f;
    m_27c = 1.0f;
    m_1f8 = 0;
    m_24c = 0;
    m_280 = 0;
    m_284 = 1.0f;
    m_288 = 0;
    m_28c = 0;
    m_290 = 0;
    m_294 = 0;
    m_298 = 0;
    m_120 = -1;

    g_ObjectTable.Register(this, HashObjectName(m_szName));
}
