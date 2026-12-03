// Function: je_render_005b55a0
// Address:  0x005b55a0 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:22:09.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b55a0
/*
 * Notes:
 * Constructor for a specialized Aurora/Odyssey model node with node type flags 0x4021 (trimesh/skin/danglymesh node derived from the 0x124-byte base mesh node at 0x005B4100). It zeroes three 32-bit fields at +0x124..+0x12C, initializes eight embedded dynamic array lists (+0x130, +0x13C, +0x148, +0x154, +0x160, +0x178, +0x184, +0x194, with five invoking Allocate(0)), clears m_n1A4 (+0x1A4) and m_b1A0 (+0x1A0), sets the node type bitmask at +0x00 to 0x4021, and initializes the float parameter at +0x170 to 1.0f. Model/MDL modders reverse-engineering Jade Empire mesh node types can identify type 0x4021 and its eight embedded array offsets directly from this constructor.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CBaseNode {
    int32_t m_nType;
    char m_pad[0x120];

    CBaseNode(int32_t nArg);
    ~CBaseNode();
};

struct CListAlloc {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);

    CListAlloc() {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
        Allocate(0);
    }
    ~CListAlloc();
};

struct CListPlain {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CListPlain() {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CListPlain();
};

struct CMeshNode : public CBaseNode {
    int32_t m_n124;
    int32_t m_n128;
    int32_t m_n12C;
    CListAlloc m_list130;
    CListAlloc m_list13C;
    CListAlloc m_list148;
    CListPlain m_list154;
    CListAlloc m_list160;
    int32_t m_n16C;
    float m_f170;
    int32_t m_n174;
    CListPlain m_list178;
    CListAlloc m_list184;
    int32_t m_n190;
    CListPlain m_list194;
    uint8_t m_b1A0;
    char m_pad1A1[3];
    int32_t m_n1A4;

    CMeshNode(int32_t nArg);
};

CMeshNode::CMeshNode(int32_t nArg)
    : CBaseNode(nArg), m_n124(0), m_n128(0), m_n12C(0)
{
    m_n1A4 = 0;
    m_b1A0 = 0;
    m_nType = 0x4021;
    m_f170 = 1.0f;
}
