// Function: je_render_006305a0
// Address:  0x006305a0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:14:28.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006305a0
/*
 * Notes:
 * Constructor for a derived renderer scene-node object (size >= 0x74) that inlines its CBaseRenderNode base constructor. The base constructor initializes five 3-dword vector/list fields (+0x08, +0x14, +0x28, +0x44, +0x5C) to zero, sets an identity quaternion at +0x34 (w=1.0f, x=y=z=0), stores pNode at +0x04, and increments a global render-node instance counter. If pNode is non-null, the derived constructor reads the resource name at pNode->m_pData+0xDC, resolves it via the renderer resource lookup (0x005B61B0) into m_p70 (+0x70), and if unresolved formats a diagnostic message into a 256-byte stack buffer using 0x005D5030 with the resource name, pNode->GetName() (vtable+0x04), and pNode->m_pData->m_p08+0x08. Graphics modders debugging missing textures, shaders, or model materials can hook 0x005D5030 here.
 */

typedef int int32_t;

struct CSub08 {
    char m_pad0[0x08];
    char m_sz08[1];
};

struct CNodeData {
    char m_pad0[0x08];
    CSub08* m_p08;
    char m_padC[0xd0];
    char m_szDC[1];
};

struct CNode {
    CNodeData* m_pData;
    virtual void V00();
    virtual const char* GetName();
};

extern int32_t g_nNodeCount;
extern void* __cdecl FindResource(const char* szName, const char* szType, int32_t a, int32_t b, int32_t c);
extern void __cdecl FormatLog(char* szOut, int32_t nMax, const char* szFmt, ...);

struct CZero3 {
    int32_t a, b, c;
    CZero3() { a = 0; b = 0; c = 0; }
};

struct CQuat {
    float w, x, y, z;
    CQuat() { z = 0; y = 0; x = 0; w = 1.0f; }
};

struct CBaseRenderNode {
    CNode* m_pNode;
    CZero3 m_z08;
    CZero3 m_z14;
    int32_t m_n20;
    int32_t m_n24;
    CZero3 m_z28;
    CQuat m_q34;
    CZero3 m_z44;
    int32_t m_n50;
    int32_t m_n54;
    int32_t m_n58;
    CZero3 m_z5C;
    int32_t m_n68;
    int32_t m_n6C;

    CBaseRenderNode(CNode* pNode) {
        m_pNode = pNode;
        g_nNodeCount++;
    }
    virtual ~CBaseRenderNode();
};

struct CDerivedRenderNode : public CBaseRenderNode {
    void* m_p70;

    CDerivedRenderNode(CNode* pNode, int32_t nUnused);
    virtual ~CDerivedRenderNode();
};

CDerivedRenderNode::CDerivedRenderNode(CNode* pNode, int32_t nUnused)
    : CBaseRenderNode(pNode)
{
    if (pNode != 0) {
        const char* pName = pNode->m_pData->m_szDC;
        if (pName != 0) {
            m_p70 = FindResource(pName, "shader", 0, 0, 0);
        } else {
            m_p70 = 0;
            pName = "";
        }
        if (m_p70 == 0) {
            char szBuf[256];
            FormatLog(szBuf, 256, "Missing %s on %s (%s)", pName, pNode->GetName(), pNode->m_pData->m_p08->m_sz08);
        }
    }
}
