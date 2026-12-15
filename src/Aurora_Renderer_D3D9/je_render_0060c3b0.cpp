// Function: je_render_0060c3b0
// Address:  0x0060c3b0 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:10:27.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c3b0
/*
 * Notes:
 * CAuroraCameraVolume::CAuroraCameraVolume(const char* sName, int nArg2, int nArg3, int nArg4, float fArg5, float fArg6, float fArg7, float fArg8) is an 8-parameter __thiscall constructor in Aurora_Renderer_D3D9.cpp that initializes a named camera/projection volume object derived from CAuroraRenderObject, clamps its angular parameters to [0, 89] degrees, takes absolute values of its distance bounds, and builds its internal volume geometry.
 * 
 * Object layout:
 * - +0x00..+0x0F: CAuroraRenderObject base (+0x00 vtable, +0x04 m_bInitialized, +0x08 m_nRefCount, +0x0C m_nFlags), zeroed in the base constructor (EH state 0).
 * - +0x10: CAuroraStringRef m_sName (4-byte managed string handle, zero-initialized with non-trivial destructor registering EH state 1, populated via Assign(sName)).
 * - +0x14, +0x18, +0x1C: integer configuration parameters stored from nArg3, nArg2, and nArg4 respectively.
 * - +0x20, +0x24: float m_fAngleX, m_fAngleY clamped via MIN(ABS(f), 89.0f) to avoid degenerate 90-degree singularities.
 * - +0x28, +0x2C: float m_fRangeMin, m_fRangeMax set to ABS(fArg7) and ABS(fArg8).
 * - +0x30, +0x34, +0x38: zeroed state fields (int, int, unsigned char), followed by RebuildVolume().
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /EHsc), the MIN_F(ABS_F(x), 89.0f) macro evaluates ABS_F(x) twice on the < 89.0f path, producing the exact double fcomp 0.0f / fchs sequence observed in the binary. Assigning m_nField18, m_nField14, m_nField1C in parameter order matches the interleaved load/store scheduling before the first x87 comparison.
 */

#include <stddef.h>

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
#define MIN_F(a, b) ((a) < (b) ? (a) : (b))

class CAuroraStringRef {
public:
    char* m_pData;

    CAuroraStringRef() : m_pData(0) {}
    ~CAuroraStringRef();
    void Assign(const char* sName);
};

class CAuroraRenderObject {
public:
    unsigned char m_bInitialized;
    unsigned char m_pad05[3];
    int m_nRefCount;
    int m_nFlags;

    CAuroraRenderObject() {
        m_nRefCount = 0;
        m_nFlags = 0;
        m_bInitialized = 0;
    }
    virtual ~CAuroraRenderObject();
};

class CAuroraCameraVolume : public CAuroraRenderObject {
public:
    CAuroraStringRef m_sName;
    int m_nField14;
    int m_nField18;
    int m_nField1C;
    float m_fAngleX;
    float m_fAngleY;
    float m_fRangeMin;
    float m_fRangeMax;
    int m_nField30;
    int m_nField34;
    unsigned char m_bDirty;

    CAuroraCameraVolume(const char* sName, int nArg2, int nArg3, int nArg4, float fArg5, float fArg6, float fArg7, float fArg8);
    virtual ~CAuroraCameraVolume();
    void RebuildVolume();
};

CAuroraCameraVolume::CAuroraCameraVolume(const char* sName, int nArg2, int nArg3, int nArg4, float fArg5, float fArg6, float fArg7, float fArg8) {
    m_sName.Assign(sName);
    m_nField18 = nArg2;
    m_nField14 = nArg3;
    m_nField1C = nArg4;
    m_fAngleX = MIN_F(ABS_F(fArg5), 89.0f);
    m_fAngleY = MIN_F(ABS_F(fArg6), 89.0f);
    m_fRangeMin = ABS_F(fArg7);
    m_fRangeMax = ABS_F(fArg8);
    m_nField30 = 0;
    m_nField34 = 0;
    m_bDirty = 0;
    RebuildVolume();
}
