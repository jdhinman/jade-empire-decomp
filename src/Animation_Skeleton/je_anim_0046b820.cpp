// Function: je_anim_0046b820
// Address:  0x0046b820 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:19:02.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b820
/*
 * Notes:
 * Constructor CAnimationState::CAnimationState (0x0046b820, 324 bytes) in Animation_Skeleton.cpp.
 * 
 * Role & Subsystem:
 * Default-constructs a 0xc0-byte animation playback/blending state object, initializing its embedded handle/channel sub-objects and four 12-byte CExoAnimString members under SEH, then setting default object ID, unit bone/blend/scale weights, sentinel indices, flags, and empty string values.
 * 
 * Layout & Key Offsets:
 * - +0x00: m_nObjectId (u32, initialized to 0x80000000 invalid ID)
 * - +0x08: m_handleSlot (CAnimHandleSlot, default-constructed to NULL and cleared)
 * - +0x10..+0x17: m_channels (CAnimChannelPair, two pointers default-constructed to NULL and cleared)
 * - +0x18..+0x4f: m_aBoneWeights[14] (14 floats initialized to 1.0f)
 * - +0x50: m_nAnimIndex (-1)
 * - +0x54, +0x80, +0x94, +0xa4: four 12-byte CExoAnimString members (SEH states 0..3), each assigned ""
 * - +0x60/+0x78/+0x7c: index/frame fields initialized to -1; +0x64/+0x68/+0x6c/+0x74/+0xb0..+0xb8: float weights/scales initialized to 1.0f; +0x70/+0x8c/+0x90/+0xa0/+0xbc: flag/mode fields initialized to 0
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /EHsc) hoists 0 into ebx and 1.0f (0x3f800000) into edi across the four CExoAnimString::operator=(const char*) calls, while embedded sub-object constructors and inline Clear() methods reproduce exact store and push scheduling around SEH state 3.
 */

#include "je_common.h"

struct CExoAnimString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CExoAnimString();
    ~CExoAnimString();
    CExoAnimString& operator=(const char* pStr);
};

struct CAnimHandleSlot {
    void* m_pHandle;

    CAnimHandleSlot() : m_pHandle(0) {}
    void Clear() { m_pHandle = 0; }
};

struct CAnimChannelPair {
    void* m_pPrimary;
    void* m_pSecondary;

    CAnimChannelPair() : m_pPrimary(0), m_pSecondary(0) {}
    void Clear() {
        m_pPrimary = 0;
        m_pSecondary = 0;
    }
};

class CAnimationState {
public:
    unsigned int m_nObjectId;        // +0x00
    unsigned int m_nPad04;           // +0x04
    CAnimHandleSlot m_handleSlot;    // +0x08
    unsigned int m_nPad0c;           // +0x0c
    CAnimChannelPair m_channels;     // +0x10..+0x17
    float m_aBoneWeights[14];        // +0x18..+0x4f
    int m_nAnimIndex;                // +0x50
    CExoAnimString m_sPrimaryAnim;   // +0x54..+0x5f
    int m_nPrimaryId;                // +0x60
    float m_fPrimarySpeed;           // +0x64
    float m_fBlendWeightA;           // +0x68
    float m_fBlendWeightB;           // +0x6c
    int m_nFlags;                    // +0x70
    float m_fBlendScale;             // +0x74
    int m_nStartFrame;               // +0x78
    int m_nEndFrame;                 // +0x7c
    CExoAnimString m_sSecondaryAnim; // +0x80..+0x8b
    int m_nSecondaryFlags;           // +0x8c
    int m_nSecondaryMode;            // +0x90
    CExoAnimString m_sOverlayAnim;   // +0x94..+0x9f
    int m_nOverlayFlags;             // +0xa0
    CExoAnimString m_sEventTag;      // +0xa4..+0xaf
    float m_fScaleX;                 // +0xb0
    float m_fScaleY;                 // +0xb4
    float m_fScaleZ;                 // +0xb8
    int m_nActive;                   // +0xbc

    CAnimationState();
};

CAnimationState::CAnimationState() {
    m_nObjectId = 0x80000000;
    m_handleSlot.Clear();
    m_channels.Clear();

    m_fBlendWeightA = 1.0f;
    m_fBlendWeightB = 1.0f;
    m_fBlendScale = 1.0f;
    m_aBoneWeights[0] = 1.0f;
    m_aBoneWeights[1] = 1.0f;
    m_aBoneWeights[2] = 1.0f;
    m_aBoneWeights[3] = 1.0f;
    m_aBoneWeights[4] = 1.0f;
    m_aBoneWeights[5] = 1.0f;
    m_aBoneWeights[6] = 1.0f;
    m_aBoneWeights[7] = 1.0f;
    m_aBoneWeights[8] = 1.0f;
    m_aBoneWeights[9] = 1.0f;
    m_aBoneWeights[10] = 1.0f;
    m_aBoneWeights[11] = 1.0f;
    m_aBoneWeights[12] = 1.0f;
    m_aBoneWeights[13] = 1.0f;
    m_nAnimIndex = -1;
    m_sPrimaryAnim = "";

    m_nPrimaryId = -1;
    m_fPrimarySpeed = 1.0f;
    m_nFlags = 0;
    m_nStartFrame = -1;
    m_nEndFrame = -1;
    m_sSecondaryAnim = "";

    m_nSecondaryFlags = 0;
    m_nSecondaryMode = 0;
    m_sOverlayAnim = "";

    m_nOverlayFlags = 0;
    m_sEventTag = "";

    m_fScaleX = 1.0f;
    m_fScaleY = 1.0f;
    m_fScaleZ = 1.0f;
    m_nActive = 0;
}
