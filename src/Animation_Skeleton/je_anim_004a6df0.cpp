// Function: je_anim_004a6df0
// Address:  0x004a6df0 (346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:34:46.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a6df0
/*
 * Notes:
 * Default constructor CAnimSkeletonData::CAnimSkeletonData() in the animation/skeleton subsystem, inheriting from CBaseAnimResource (0xa0 B) and initializing localized text, resref, skeleton sub-data, color/stat defaults, and a 50-element animation slot array.
 * 
 * Class Layout & Key Offsets:
 * - +0x00 CBaseAnimResource (0xa0 B): polymorphic base class (SEH state 0).
 * - +0xa0 m_sName (CLocalizedString, 0x14 B): CExoString + m_nStrRef (-1) + m_nFlags (1), SEH state 1.
 * - +0xb4 m_sDescription (CExoString, 0x0c B): SEH state 2.
 * - +0xc0 m_ResRef (CResRef, 0x10 B): default-constructed via 0x654d20.
 * - +0xd0..+0xec: m_bFlagD0 (0), m_nStatD4 (0), m_nStatD8..E4 (100), m_nFieldE8 (0), m_nFieldEC (-1).
 * - +0xf0 m_vColor (CVector, 0x0c B): zero-initialized by default ctor, then assigned CVector(0.5f, 0.5f, 0.5f).
 * - +0xfc m_nFieldFC (1); +0x108 m_sTag (CExoString, SEH state 3); +0x114/+0x118 (0).
 * - +0x11c m_SubData (CSkeletonSubData, 0x78 B): constructed via 0x4a7230.
 * - +0x194 m_aSlots[50] (8 B each, 400 B total): each element default-constructed then bulk-zeroed via memset (rep stosd with ecx=0x64).
 * - +0x324 m_nField324 (0).
 * 
 * Codegen Notes:
 * - Placing m_vColor = CVector(0.5f, 0.5f, 0.5f) after the 100-valued stat stores lets MSVC 7.1 hoist mov ecx, 0x64 into the exact slot shared by the 4 stat writes and the 100-dword rep stosd, matching all 75 instructions and the 0x10-byte stack frame.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;

    CExoString();
    ~CExoString();
};

class CLocalizedString {
public:
    CExoString m_sText;
    int m_nStrRef;
    int m_nFlags;

    CLocalizedString() : m_sText() {
        m_nStrRef = -1;
        m_nFlags = 1;
    }
};

class CResRef {
public:
    char m_szResRef[16];

    CResRef();
};

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CSkeletonSubData {
    unsigned char m_padBody[0x78];

    CSkeletonSubData();
};

struct SAnimSlot {
    int m_nId;
    unsigned char m_bFlagA;
    unsigned char m_bFlagB;
    unsigned char m_pad[2];

    SAnimSlot() {
        m_bFlagB = 0;
        m_bFlagA = 0;
        m_nId = 0;
    }
};

class CBaseAnimResource {
public:
    unsigned char m_padBase[0x9c];

    CBaseAnimResource();
    virtual ~CBaseAnimResource();
};

class CAnimSkeletonData : public CBaseAnimResource {
public:
    CLocalizedString m_sName;        // +0xa0
    CExoString m_sDescription;       // +0xb4
    CResRef m_ResRef;                // +0xc0
    unsigned char m_bFlagD0;         // +0xd0
    unsigned char m_padD1[3];
    int m_nStatD4;                   // +0xd4
    int m_nStatD8;                   // +0xd8
    int m_nStatDC;                   // +0xdc
    int m_nStatE0;                   // +0xe0
    int m_nStatE4;                   // +0xe4
    int m_nFieldE8;                  // +0xe8
    int m_nFieldEC;                  // +0xec
    CVector m_vColor;                // +0xf0
    int m_nFieldFC;                  // +0xfc
    unsigned char m_pad100[8];
    CExoString m_sTag;               // +0x108
    int m_nField114;                 // +0x114
    int m_nField118;                 // +0x118
    CSkeletonSubData m_SubData;      // +0x11c
    SAnimSlot m_aSlots[50];          // +0x194
    int m_nField324;                 // +0x324

    CAnimSkeletonData();
    virtual ~CAnimSkeletonData();
};

CAnimSkeletonData::CAnimSkeletonData()
    : CBaseAnimResource(),
      m_sName(),
      m_sDescription(),
      m_ResRef(),
      m_vColor(),
      m_sTag(),
      m_SubData() {
    m_bFlagD0 = 0;
    m_nStatD4 = 0;
    m_nStatD8 = 100;
    m_nStatDC = 100;
    m_nStatE0 = 100;
    m_nStatE4 = 100;
    m_vColor = CVector(0.5f, 0.5f, 0.5f);
    m_nField118 = 0;
    m_nFieldE8 = 0;
    m_nField114 = 0;
    m_nField324 = 0;
    m_nFieldEC = -1;
    m_nFieldFC = 1;
    memset(m_aSlots, 0, sizeof(m_aSlots));
}
