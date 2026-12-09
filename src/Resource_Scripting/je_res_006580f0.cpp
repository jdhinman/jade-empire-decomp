// Function: je_res_006580f0
// Address:  0x006580f0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:11.844Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006580f0
/*
 * Notes:
 * Exact clean-room match for je_res_006580f0.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class C2DATable {
public:
    uint8_t m_pad00[0x2c];
    int32_t m_nCols2C;
    int32_t m_nRows30;
    uint8_t m_pad34[0x08];
    CExoString* m_pColHeaders3C;
    CExoString* m_pRowLabels40;
    CExoString* m_pCells44;

    int32_t AllocateCells();
};

int32_t C2DATable::AllocateCells() {
    if (m_nCols2C > 0 && m_nRows30 > 0) {
        m_pCells44 = new CExoString[(m_nCols2C + 1) * m_nRows30 + m_nCols2C];
        if (!m_pCells44) {
            return 0;
        }
        m_pColHeaders3C = m_pCells44 + m_nRows30 * m_nCols2C;
        m_pRowLabels40 = m_pColHeaders3C + m_nCols2C;
    }
    return 1;
}
