// Function: je_render_005b36f0
// Address:  0x005b36f0 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:00:27.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b36f0
/*
 * Notes:
 * Constructor for a named renderer resource/animation node (CRenderNode) storing a fixed 32-byte name buffer at +0x08, two integer/pointer metadata fields at +0x28 and +0x2c, two embedded CExoArrayList<int32_t> containers at +0x30 and +0x3c, a counter/handle at +0x48, an active/dirty flag byte at +0x4c (defaulting to 1), and two static descriptor/callback pointers at +0x00 and +0x04. After default-constructing both array lists with EH unwind tracking (states 0 and 1), it copies the node name (max 32 chars), resets scalar fields, invokes inlined Allocate(0) on both lists (which retains the copy-and-free loop structure after constant-folding nSize = 0), and sets the +0x00/+0x04 pointers.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

void __cdecl CopyStr(char* dst, const char* src, int32_t nMax);

struct CExoArrayList {
    int32_t* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    ~CExoArrayList();

    void Allocate(int32_t nSize) {
        int32_t* pOld = m_pData;
        int32_t nCopy = (m_nCount > nSize) ? nSize : m_nCount;
        m_nAlloc = nSize;
        if (nSize > 0) {
            m_pData = new int32_t[nSize];
        } else {
            m_pData = 0;
        }
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
        m_nCount = nSize;
    }
};

struct CRenderNode {
    const char* m_p00;
    const char* m_p04;
    char m_szName[0x20];
    int32_t m_n28;
    int32_t m_n2C;
    CExoArrayList m_arr30;
    CExoArrayList m_arr3C;
    int32_t m_n48;
    uint8_t m_b4C;

    CRenderNode(const char* szName);
};

CRenderNode::CRenderNode(const char* szName) {
    CopyStr(m_szName, szName, 0x20);
    m_n28 = 0;
    m_b4C = 1;
    m_n48 = 0;
    m_n2C = 0;
    m_arr3C.Allocate(0);
    m_arr30.Allocate(0);
    m_p00 = "str0";
    m_p04 = "str4";
}
