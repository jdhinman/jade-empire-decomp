// Function: je_render_005e4ca0
// Address:  0x005e4ca0 (386 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:45:01.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4ca0
/*
 * Notes:
 * CAurDebugText::CAurDebugText constructs an on-screen debug text overlay entry in the Aurora renderer, replacing any previously registered debug text entries whose horizontal character span overlaps on the same screen row.
 * 
 * Parameters: const char* szText (source message copied up to 1024 bytes), int nCol (starting character column), int nRow (screen text row), float fDuration (display lifetime in seconds).
 * 
 * Key globals and fields: g_aDebugTexts (global CAuroraArray<CAurDebugText*> list), g_vDefaultTextColor and g_vDefaultShadowColor (default RGBA float quadruples, all 1.0f). On CAurDebugText: m_szText[1024] (+0x000), m_nLength (+0x400), m_fRemaining (+0x404), m_fDuration (+0x408), m_vTextColor (+0x40C), m_vShadowColor (+0x41C), m_nCol (+0x42C), and m_nRow (+0x430).
 * 
 * Algorithm: Copies szText into m_szText (up to 1024 bytes), initializes m_fRemaining = m_fDuration = fDuration, m_nCol = nCol, m_nRow = nRow, snapshots i = g_aDebugTexts.m_nCount, and computes m_nLength = strlen(szText). Iterates backward through g_aDebugTexts[i]; for any existing entry on the same row whose column interval [m_nCol, m_nCol + m_nLength] intersects this entry's interval, deletes g_aDebugTexts[i] (whose inline destructor unregisters the pointer from g_aDebugTexts). Appends this to g_aDebugTexts (growing capacity 0->8 or *2) and initializes m_vTextColor and m_vShadowColor component-wise from defaults.
 * 
 * Compiler codegen details: Direct g_aDebugTexts[i] indexing causes MSVC 7.1 to preserve the null check before the inlined destructor/operator delete and emit the exact ebp-based overlap addition; chained assignment m_fRemaining = m_fDuration = fDuration reproduces the exact prologue store schedule.
 */

#include <string.h>

extern "C" void CopyTextN(char* pDst, const char* pSrc, int nMaxLen);

struct STextColor {
    float r;
    float g;
    float b;
    float a;
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    T& operator[](int i) { return m_pElements[i]; }
    void Remove(const T& item);
    void Allocate(int nSize);

    void Add(T item) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }
};

class CAurDebugText;
extern CAuroraArray<CAurDebugText*> g_aDebugTexts;
extern STextColor g_vDefaultTextColor;
extern STextColor g_vDefaultShadowColor;

class CAurDebugText {
public:
    char m_szText[1024];
    int m_nLength;
    float m_fRemaining;
    float m_fDuration;
    STextColor m_vTextColor;
    STextColor m_vShadowColor;
    int m_nCol;
    int m_nRow;

    CAurDebugText(const char* szText, int nCol, int nRow, float fDuration);
    ~CAurDebugText() {
        CAurDebugText* pSelf = this;
        g_aDebugTexts.Remove(pSelf);
    }
};

CAurDebugText::CAurDebugText(const char* szText, int nCol, int nRow, float fDuration) {
    CopyTextN(m_szText, szText, 1024);
    m_fRemaining = m_fDuration = fDuration;
    m_nCol = nCol;
    m_nRow = nRow;
    int i = g_aDebugTexts.m_nCount;
    m_nLength = (int)strlen(szText);

    while (i != 0) {
        --i;
        if (((g_aDebugTexts[i]->m_nCol <= m_nCol && g_aDebugTexts[i]->m_nCol + g_aDebugTexts[i]->m_nLength >= m_nCol) ||
             (m_nCol <= g_aDebugTexts[i]->m_nCol && m_nCol + m_nLength >= g_aDebugTexts[i]->m_nCol)) &&
            g_aDebugTexts[i]->m_nRow == m_nRow) {
            delete g_aDebugTexts[i];
        }
    }

    g_aDebugTexts.Add(this);
    m_vTextColor.r = g_vDefaultTextColor.r;
    m_vTextColor.g = g_vDefaultTextColor.g;
    m_vTextColor.b = g_vDefaultTextColor.b;
    m_vTextColor.a = g_vDefaultTextColor.a;
    m_vShadowColor.r = g_vDefaultShadowColor.r;
    m_vShadowColor.g = g_vDefaultShadowColor.g;
    m_vShadowColor.b = g_vDefaultShadowColor.b;
    m_vShadowColor.a = g_vDefaultShadowColor.a;
}
