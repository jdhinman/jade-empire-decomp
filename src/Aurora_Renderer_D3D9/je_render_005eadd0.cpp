// Function: je_render_005eadd0
// Address:  0x005eadd0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:48:16.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eadd0
/*
 * Notes:
 * Constructs a `CVisualAsset` render asset object (`0x005eadd0`) in the Aurora D3D9 renderer, invoking the `CBaseAsset` base constructor (0x006165e0), zero-initializing member fields and five embedded dynamic list containers, setting the default transform to zero position and identity quaternion, and copying the asset name string.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CVisualAsset` (derives from `CBaseAsset`, 0x4c bytes).
 *   - `+0x4c..+0x60`: six 32-bit scalar/pointer fields zeroed in order.
 *   - `+0x64..+0x8b`: five 8-byte `CSimpleList` containers (`m_pData` at `+0`, `m_nNum` at `+4`) whose default constructor stores `m_nNum = 0` before `m_pData = 0`.
 *   - `+0x90..+0x98`: 3D position vector (`m_fPosX`, `m_fPosY`, `m_fPosZ`) initialized to `0.0f`.
 *   - `+0x9c..+0xab`: orientation quaternion `m_qOrient` (`w`, `x`, `y`, `z`) initialized to `(1.0f, 0.0f, 0.0f, 0.0f)`.
 *   - `+0xac`: 32-bit field `m_nFieldAC` zeroed after the name copy.
 *   - `+0xb0..+0xef`: 64-byte fixed name buffer `m_sName` populated via `strcpy`.
 *   - `+0xf0`, `+0xf2`, `+0xf3`: three status/flag bytes cleared to `0`.
 * - `sName`: null-terminated `const char*` asset name.
 * 
 * Compiler codegen notes:
 * - Writing `m_nNum = 0; m_pData = 0;` in `CSimpleList::CSimpleList()` and `z = 0; y = 0; x = 0; w = 1.0f;` in `CAssetQuat::CAssetQuat()` reproduces the exact reverse store pairs and `0x3f800000` immediate store. `strcpy` is emitted inline as a tight relative-offset byte copy loop (`sub edi, ecx; mov dl, [ecx]; mov [edi+ecx], dl`).
 */

extern "C" char* strcpy(char* dst, const char* src);

struct CBaseAsset {
    unsigned char m_pad00[0x4c];
    CBaseAsset();
};

struct CSimpleList {
    void* m_pData;
    int m_nNum;

    CSimpleList() {
        m_nNum = 0;
        m_pData = 0;
    }
};

struct CAssetQuat {
    float w;
    float x;
    float y;
    float z;

    CAssetQuat() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

class CVisualAsset : public CBaseAsset {
public:
    unsigned int m_nField4c;
    unsigned int m_nField50;
    unsigned int m_nField54;
    unsigned int m_nField58;
    unsigned int m_nField5c;
    unsigned int m_nField60;
    CSimpleList m_aList64;
    CSimpleList m_aList6c;
    CSimpleList m_aList74;
    CSimpleList m_aList7c;
    CSimpleList m_aList84;
    unsigned int m_nPad8c;
    float m_fPosX;
    float m_fPosY;
    float m_fPosZ;
    CAssetQuat m_qOrient;
    unsigned int m_nFieldAC;
    char m_sName[0x40];
    unsigned char m_bFlagF0;
    unsigned char m_bPadF1;
    unsigned char m_bFlagF2;
    unsigned char m_bFlagF3;

    CVisualAsset(const char* sName);
};

CVisualAsset::CVisualAsset(const char* sName)
    : CBaseAsset(),
      m_nField4c(0),
      m_nField50(0),
      m_nField54(0),
      m_nField58(0),
      m_nField5c(0),
      m_nField60(0),
      m_aList64(),
      m_aList6c(),
      m_aList74(),
      m_aList7c(),
      m_aList84(),
      m_fPosX(0.0f),
      m_fPosY(0.0f),
      m_fPosZ(0.0f),
      m_qOrient()
{
    strcpy(m_sName, sName);
    m_bFlagF0 = 0;
    m_nFieldAC = 0;
    m_bFlagF2 = 0;
    m_bFlagF3 = 0;
}
