// Function: je_render_0059c070
// Address:  0x0059c070 (2042 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:29:07.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059c070
/*
 * Notes:
 * CAurTexture::ParseTXILine (0x0059c070, 2,042 bytes, Aurora_Renderer_D3D9.cpp) parses a single trimmed line from a .txi texture-info file, instantiating procedural texture generators and populating texture metadata fields.
 * 
 * Parameters & Layout:
 * - this (CAurTexture*): float fields m_fBumpMapScaling (+0x0c), m_fBumpIntensity (+0x10), m_fAlphaMean (+0x14), m_fByteMean (+0x18), m_fGamma (+0x1c), m_fEnvMapAlpha (+0x20), m_fDiffuseBumpIntensity (+0x24), m_fSpecularBumpIntensity (+0x28); pointers m_pProcTex (+0x2c, CAurProcTexture*), m_pTXIData (+0x30, CAurTXIData*); float[3] m_fSpecularColor (+0x40); int16_t fields m_nDownsampleMax (+0x8c), m_nDownsampleMin (+0x8e), m_nDownsampleCur (+0x90), m_nClamp (+0x94), m_nNumX (+0x96), m_nNumY (+0x98), m_nFileRange (+0x9a), m_nDefaultWidth (+0x9c), m_nDefaultHeight (+0x9e), m_nMipmapLevels (+0xa0), m_nFilter (+0xb2); int32_t m_nIsBumpMap (+0xa8); uint8_t flags m_bTemporary (+0xa4), m_bIsDiffuseBumpMap (+0xac), m_bIsSpecularBumpMap (+0xad), m_bIsEnvMapped (+0xae), m_bIs3DTexture (+0xaf), m_bCube (+0xb0), m_bMipmap (+0xb1), m_bMapTexelsToPixels (+0xb4), m_bIsCompressed (+0xb5), m_bFieldC1 (+0xc1).
 * - Parameter: const char* szLine (whitespace-trimmed TXI directive line).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a 64-byte stack buffer szProcType[0] = '\0'. Checks "proceduretype" via _stricmp(..., ExtractTXIKeyword(szLine)); on match extracts the value via ParseTXIString(szLine + 13, szProcType).
 * 2. If strlen(szProcType) is non-zero, deletes and clears any existing m_pProcTex, then checks eight procedural texture names via intrinsic strcmp: "water" (CAurProcWater, 0x6c), "life" (CAurProcLife, 0x3c), "perlin" (CAurProcPerlin, 0x44), "arturo" (CAurProcArturo, 0x54), "wave" (CAurProcWave, 0x40), "cycle" (CAurProcCycle, 0x48), "random" (clears m_bFieldC1, CAurProcRandom, 0x40), and "ringtexdistort" (clears m_bFieldC1, CAurProcRingDistort, 0x40).
 * 3. Sequentially matches 29 TXI directive keywords via _stricmp(keyword, ExtractTXIKeyword(szLine)) and parses their payloads using ParseTXIBool, ParseTXIShort, ParseTXIFloat, ParseTXIInt, and ParseTXIVec3 into the corresponding CAurTexture members.
 * 4. Forwards szLine to m_pTXIData->ParseLine(szLine) and, if m_pProcTex is non-null, to m_pProcTex->ParseTXILine(szLine) (vtable +0x0c).
 * 5. If m_nDownsampleMin > 0, synchronizes m_nDownsampleCur = m_nDownsampleMin.
 * 
 * Codegen Details:
 * - Uses /GS stack protection (64-byte szProcType + 4-byte new temp + 4-byte cookie = sub esp, 0x48) and 8 C++ EH unwind states (0..7) for the eight procedural texture allocations.
 * - Inline derived constructors for CAurProcLife, CAurProcPerlin, CAurProcRandom, and CAurProcRingDistort call the base CAurProcTexture(this) constructor, install their derived vtable pointers, and zero +0x38/+0x3c for Random/RingDistort.
 * - Hoisting int16_t* pMipmapLevels = &m_nMipmapLevels before "m_bIsCompressed" keeps esi live across L35..L358 and aligns the scratch register round-robin phase across all 651 instructions.
 */

#include <string.h>

extern "C" {
    const char* __cdecl ExtractTXIKeyword(const char* szLine);
    int32_t __cdecl _stricmp(const char* s1, const char* s2);
    void __cdecl ParseTXIString(const char* szVal, char* szOut);
    void __cdecl ParseTXIBool(const char* szVal, uint8_t* pOut);
    void __cdecl ParseTXIShort(const char* szVal, int16_t* pOut);
    void __cdecl ParseTXIFloat(const char* szVal, float* pOut);
    void __cdecl ParseTXIInt(const char* szVal, int32_t* pOut);
    void __cdecl ParseTXIVec3(const char* szVal, float* pOut);
}

class CAurTexture;

class CAurProcTexture {
public:
    unsigned char m_pad04[0x34];

    CAurProcTexture(CAurTexture* pTex);
    virtual ~CAurProcTexture();
    virtual void V01();
    virtual void V02();
    virtual void ParseTXILine(const char* szLine); // +0x0c
};

class CAurProcWater : public CAurProcTexture {
public:
    unsigned char m_pad38[0x34];
    CAurProcWater(CAurTexture* pTex);
    virtual ~CAurProcWater();
};

class CAurProcLife : public CAurProcTexture {
public:
    unsigned char m_pad38[0x04];
    CAurProcLife(CAurTexture* pTex) : CAurProcTexture(pTex) {}
    virtual ~CAurProcLife();
};

class CAurProcPerlin : public CAurProcTexture {
public:
    unsigned char m_pad38[0x0c];
    CAurProcPerlin(CAurTexture* pTex) : CAurProcTexture(pTex) {}
    virtual ~CAurProcPerlin();
};

class CAurProcArturo : public CAurProcTexture {
public:
    unsigned char m_pad38[0x1c];
    CAurProcArturo(CAurTexture* pTex);
    virtual ~CAurProcArturo();
};

class CAurProcWave : public CAurProcTexture {
public:
    unsigned char m_pad38[0x08];
    CAurProcWave(CAurTexture* pTex);
    virtual ~CAurProcWave();
};

class CAurProcCycle : public CAurProcTexture {
public:
    unsigned char m_pad38[0x10];
    CAurProcCycle(CAurTexture* pTex);
    virtual ~CAurProcCycle();
};

class CAurProcRandom : public CAurProcTexture {
public:
    int32_t m_nField38; // +0x38
    int32_t m_nField3C; // +0x3c
    CAurProcRandom(CAurTexture* pTex) : CAurProcTexture(pTex), m_nField38(0), m_nField3C(0) {}
    virtual ~CAurProcRandom();
};

class CAurProcRingDistort : public CAurProcTexture {
public:
    int32_t m_nField38; // +0x38
    int32_t m_nField3C; // +0x3c
    CAurProcRingDistort(CAurTexture* pTex) : CAurProcTexture(pTex), m_nField38(0), m_nField3C(0) {}
    virtual ~CAurProcRingDistort();
};

struct CAurTXIData {
    void ParseLine(const char* szLine);
};

class CAurTexture {
public:
    unsigned char m_pad00[0x0c];
    float m_fBumpMapScaling;        // +0x0c
    float m_fBumpIntensity;         // +0x10
    float m_fAlphaMean;             // +0x14
    float m_fByteMean;              // +0x18
    float m_fGamma;                 // +0x1c
    float m_fEnvMapAlpha;           // +0x20
    float m_fDiffuseBumpIntensity;  // +0x24
    float m_fSpecularBumpIntensity; // +0x28
    CAurProcTexture* m_pProcTex;    // +0x2c
    CAurTXIData* m_pTXIData;        // +0x30
    unsigned char m_pad34[0x0c];
    float m_fSpecularColor[3];      // +0x40
    unsigned char m_pad4C[0x40];
    int16_t m_nDownsampleMax;       // +0x8c
    int16_t m_nDownsampleMin;       // +0x8e
    int16_t m_nDownsampleCur;       // +0x90
    unsigned char m_pad92[0x02];
    int16_t m_nClamp;               // +0x94
    int16_t m_nNumX;                // +0x96
    int16_t m_nNumY;                // +0x98
    int16_t m_nFileRange;           // +0x9a
    int16_t m_nDefaultWidth;        // +0x9c
    int16_t m_nDefaultHeight;       // +0x9e
    int16_t m_nMipmapLevels;        // +0xa0
    unsigned char m_padA2[0x02];
    uint8_t m_bTemporary;           // +0xa4
    unsigned char m_padA5[0x03];
    int32_t m_nIsBumpMap;           // +0xa8
    uint8_t m_bIsDiffuseBumpMap;    // +0xac
    uint8_t m_bIsSpecularBumpMap;   // +0xad
    uint8_t m_bIsEnvMapped;         // +0xae
    uint8_t m_bIs3DTexture;         // +0xaf
    uint8_t m_bCube;                // +0xb0
    uint8_t m_bMipmap;              // +0xb1
    int16_t m_nFilter;              // +0xb2
    uint8_t m_bMapTexelsToPixels;   // +0xb4
    uint8_t m_bIsCompressed;        // +0xb5
    unsigned char m_padB6[0x0b];
    uint8_t m_bFieldC1;             // +0xc1

    void ParseTXILine(const char* szLine);
};

void CAurTexture::ParseTXILine(const char* szLine) {
    char szProcType[64];
    szProcType[0] = '\0';

    if (!_stricmp("proceduretype", ExtractTXIKeyword(szLine))) {
        ParseTXIString(szLine + 13, szProcType);
    }

    if (strlen(szProcType)) {
        if (m_pProcTex) {
            delete m_pProcTex;
            m_pProcTex = 0;
        }
        if (!strcmp(szProcType, "water")) {
            m_pProcTex = new CAurProcWater(this);
        }
        if (!strcmp(szProcType, "life")) {
            m_pProcTex = new CAurProcLife(this);
        }
        if (!strcmp(szProcType, "perlin")) {
            m_pProcTex = new CAurProcPerlin(this);
        }
        if (!strcmp(szProcType, "arturo")) {
            m_pProcTex = new CAurProcArturo(this);
        }
        if (!strcmp(szProcType, "wave")) {
            m_pProcTex = new CAurProcWave(this);
        }
        if (!strcmp(szProcType, "cycle")) {
            m_pProcTex = new CAurProcCycle(this);
        }
        if (!strcmp(szProcType, "random")) {
            m_bFieldC1 = 0;
            m_pProcTex = new CAurProcRandom(this);
        }
        if (!strcmp(szProcType, "ringtexdistort")) {
            m_bFieldC1 = 0;
            m_pProcTex = new CAurProcRingDistort(this);
        }
    }

    int16_t* pMipmapLevels = &m_nMipmapLevels;
    if (!_stricmp("m_bIsCompressed", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 15, &m_bIsCompressed);
    }
    if (!_stricmp("filerange", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 9, &m_nFileRange);
    }
    if (!_stricmp("defaultwidth", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 12, &m_nDefaultWidth);
    }
    if (!_stricmp("defaultheight", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 13, &m_nDefaultHeight);
    }
    if (!_stricmp("downsamplemax", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 13, &m_nDownsampleMax);
    }
    if (!_stricmp("downsamplemin", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 13, &m_nDownsampleMin);
    }
    if (!_stricmp("mipmap", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 6, &m_bMipmap);
    }
    if (!_stricmp("mipmaplevels", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 12, pMipmapLevels);
    }
    if (!_stricmp("filter", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 6, &m_nFilter);
    }
    if (!_stricmp("maptexelstopixels", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 17, &m_bMapTexelsToPixels);
    }
    if (!_stricmp("gamma", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 5, &m_fGamma);
    }
    if (!_stricmp("isbumpmap", ExtractTXIKeyword(szLine))) {
        ParseTXIInt(szLine + 9, &m_nIsBumpMap);
    }
    if (!_stricmp("clamp", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 5, &m_nClamp);
    }
    if (!_stricmp("alphamean", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 9, &m_fAlphaMean);
    }
    if (!_stricmp("m_fByteMean", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 11, &m_fByteMean);
    }
    if (!_stricmp("isdiffusebumpmap", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 16, &m_bIsDiffuseBumpMap);
    }
    if (!_stricmp("isspecularbumpmap", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 17, &m_bIsSpecularBumpMap);
    }
    if (!_stricmp("bumpmapscaling", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 14, &m_fBumpMapScaling);
    }
    if (!_stricmp("specularcolor", ExtractTXIKeyword(szLine))) {
        ParseTXIVec3(szLine + 13, m_fSpecularColor);
    }
    if (!_stricmp("numx", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 4, &m_nNumX);
    }
    if (!_stricmp("numy", ExtractTXIKeyword(szLine))) {
        ParseTXIShort(szLine + 4, &m_nNumY);
    }
    if (!_stricmp("cube", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 4, &m_bCube);
    }
    if (!_stricmp("bumpintensity", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 13, &m_fBumpIntensity);
    }
    if (!_stricmp("temporary", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 9, &m_bTemporary);
    }
    if (!_stricmp("isenvironmentmapped", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 19, &m_bIsEnvMapped);
    }
    if (!_stricmp("envmapalpha", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 11, &m_fEnvMapAlpha);
    }
    if (!_stricmp("diffusebumpintensity", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 20, &m_fDiffuseBumpIntensity);
    }
    if (!_stricmp("specularbumpintensity", ExtractTXIKeyword(szLine))) {
        ParseTXIFloat(szLine + 21, &m_fSpecularBumpIntensity);
    }
    if (!_stricmp("m_bIs3DTexture", ExtractTXIKeyword(szLine))) {
        ParseTXIBool(szLine + 14, &m_bIs3DTexture);
    }

    m_pTXIData->ParseLine(szLine);
    if (m_pProcTex) {
        m_pProcTex->ParseTXILine(szLine);
    }
    if (m_nDownsampleMin > 0) {
        m_nDownsampleCur = m_nDownsampleMin;
    }
}
