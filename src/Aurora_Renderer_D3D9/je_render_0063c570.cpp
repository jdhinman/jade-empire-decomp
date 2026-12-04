// Function: je_render_0063c570
// Address:  0x0063c570 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:08:19.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c570
/*
 * Notes:
 * Purpose: Constructor for a derived Aurora render-node class (AuroraMeshNode, 275 B) in Aurora_Renderer_D3D9.cpp that inherits from a multiply-inherited CBaseNode (vtable slots at +0x00 and +0x44) and initializes its bounding vectors and six CExoArrayList-style dynamic arrays.
 * Inputs & ABI: __thiscall taking one 32-bit argument (nArg, passed through to CBaseNode::CBaseNode at L13) with ret 0x4 and full VC7.1 /EHsc unwind state tracking (states 0..3 across the four allocating member arrays).
 * Behavior: Invokes CBaseNode(nArg), installs the derived primary and secondary vtables at +0x00 and +0x44, zero-initializes two 12-byte 3-element vectors at +0x248 and +0x254, constructs four dynamic array members (+0x260, +0x26c, +0x278, +0x284) each zeroing count/capacity/data and calling Allocate(0) under EH states 0..3, constructs two default-zero-capacity arrays at +0x290 and +0x29c (whose default nCap=0 conditional Allocate(nCap) branch is folded away), and sets m_nF4=0, m_n2A8=0, m_b2AC=0, and node type tag m_n134=3.
 * Modding Relevance: Identifies the exact member layout of node type 3 in Jade Empire's D3D9 scene graph (offsets +0x248..+0x2ac), useful when inspecting or extending render-node structures, custom mesh arrays, or scene-graph hooks.
 */

#include "je_common.h"

struct CZero3 {
    int32_t x, y, z;
    CZero3() : x(0), y(0), z(0) {}
};

struct CArrayAlloc {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CArrayAlloc() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(0);
    }
    ~CArrayAlloc();
    void Allocate(int32_t nCap);
};

struct CArrayPlain {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CArrayPlain(int32_t nCap = 0) {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
        if (nCap > 0) Allocate(nCap);
    }
    ~CArrayPlain();
    void Allocate(int32_t nCap);
};

class CBase1 {
public:
    uint8_t m_pad04[0x40];
    virtual ~CBase1();
};

class CBase2 {
public:
    virtual void V2();
};

class CBaseNode : public CBase1, public CBase2 {
public:
    uint8_t m_pad48[0xac];
    int32_t m_nF4;
    uint8_t m_padF8[0x3c];
    int32_t m_n134;
    uint8_t m_pad138[0x110];

    CBaseNode(int32_t nArg);
    virtual ~CBaseNode();
};

class CDerivedNode : public CBaseNode {
public:
    CZero3 m_v248;
    CZero3 m_v254;
    CArrayAlloc m_a260;
    CArrayAlloc m_a26C;
    CArrayAlloc m_a278;
    CArrayAlloc m_a284;
    CArrayPlain m_a290;
    CArrayPlain m_a29C;
    int32_t m_n2A8;
    uint8_t m_b2AC;

    CDerivedNode(int32_t nArg);
    virtual ~CDerivedNode();
    virtual void V2();
};

CDerivedNode::CDerivedNode(int32_t nArg) : CBaseNode(nArg) {
    m_nF4 = 0;
    m_n2A8 = 0;
    m_b2AC = 0;
    m_n134 = 3;
}
