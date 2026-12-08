// Function: je_crt_005517d0
// Address:  0x005517d0 (1353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:18:59.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005517d0
/*
 * Notes:
 * GuiListPanel::PopulateList (0x005517d0) populates two parallel GUI control arrays (m_listA at +0x6e4 and m_listB at +0x6f0) from the panel's 2DA table (m_p2DA at +0x148c). It reads the player's floating-point attribute at offset +0x488 (truncated to int32_t via x87 fnstcw/fldcw rounding-mode truncation), queries m_table.GetRowCount(), resizes both CExoArrayList buffers to nRows, and constructs prefix strings "A" and "B" plus a scratch name CExoString (with EH state tracking). For each row i where column 4 is present and non-zero, it reads columns 5 and 1, binds control A with name "A"+nOutIdx, assigns StrRef (col 4), field +0x4c (col 5), and event 5 callback, then binds control B with name "B"+nOutIdx and sets text from col 1. On the first visible entry (nOutIdx == 0), it caches m_listB[0].m_defaultColor (+0x1d8) into this+0x1494. Entries with nPlayerVal >= col 1 receive highlight RGB (0.91f, 0.91f, 0.91f); otherwise both controls fall back to the cached default color. MSVC 2003 note: storing m_f488 in an intermediate float before the int32_t cast aligns C2's loop-tail spill-reload ordering at L314-315 without altering any stack slot offsets.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogHolder {
    uint32_t m_pad[2];
    CLog* m_pLog;
};

extern CLogHolder* g_pLogHolder;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    CExoString(int32_t nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString operator+(const CExoString& other) const;
};

struct CColor3 {
    float r, g, b;
    CColor3() {}
    CColor3(float fr, float fg, float fb) : r(fr), g(fg), b(fb) {}
};

struct CPlayer {
    uint8_t m_pad[0x488];
    float m_f488;
};

struct CArea {
    CPlayer* GetPlayer();
};

struct CEngineHolder {
    uint8_t m_pad[0xa0];
    CArea* m_pArea;
};

extern CEngineHolder* g_pEngine;

struct C2DATable {
    virtual void Slot00();
    virtual void Slot04();
    virtual int32_t GetRowCount();
};

struct C2DA {
    uint8_t m_pad[0x1c];
    C2DATable m_table;
    int32_t GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOut);
    __forceinline int32_t GetINT(int32_t nRow, int32_t nCol) { int32_t nVal; return GetINTEntry(nRow, nCol, &nVal) ? nVal : 0; }
};

struct CTextControl {
    void SetStrRef(int32_t nStrRef);
    void SetText(const CExoString& sText);
    void SetColor(CColor3* pColor);
};

struct CSlotA {
    uint8_t m_pad0[0x4c];
    int32_t m_n4c;
    __forceinline void SetVal4C(int32_t v) { m_n4c = v; }
    uint8_t m_pad1[0x28c - 0x50];
    CTextControl m_text;
    uint8_t m_pad2[0x2c4 - 0x28d];
};

struct CSlotB {
    uint8_t m_pad0[0x1b8];
    CTextControl m_text;
    uint8_t m_pad1[0x1d8 - 0x1b9];
    CColor3 m_defaultColor;
    uint8_t m_pad2[0x1f0 - 0x1e4];
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nAlloc;
    T* m_pArray;
    void SetSize(int32_t nSize);
    __forceinline T& operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nNum) {
            g_pLogHolder->m_pLog->Assert(0x72b, "ExoArrayList.h", 0);
        }
        return m_pArray[idx];
    }
};

extern void* g_cb5;

struct GuiListPanel {
    uint8_t m_pad0[0x6e4];
    CExoArrayList<CSlotA> m_listA;
    CExoArrayList<CSlotB> m_listB;
    uint8_t m_pad1[0x148c - 0x6fc];
    C2DA* m_p2DA;
    uint8_t m_pad2[4];
    CColor3 m_defaultColor1494;

    void BindControlA(CSlotA* pSlot, CExoString* pName, int32_t bFlag);
    void BindControlB(CSlotB* pSlot, CExoString* pName, int32_t bFlag);
    void RegisterCallback(int32_t nEvent, void* pTarget, void* pCb);

    void PopulateList();
};

void GuiListPanel::PopulateList() {
    float fPlayerVal = g_pEngine->m_pArea->GetPlayer()->m_f488;
    int32_t nPlayerVal = (int32_t)fPlayerVal;
    int32_t nRows = m_p2DA->m_table.GetRowCount();

    int32_t nOutIdx = 0;
    m_listA.SetSize(nRows);
    m_listB.SetSize(nRows);

    CExoString sPrefixA("A");
    CExoString sPrefixB("B");
    CExoString sName;
    for (int32_t i = 0; i < nRows; ++i) {
        int32_t nCol4;
        if (m_p2DA->GetINTEntry(i, 4, &nCol4) && nCol4 != 0) {
            int32_t nVal5 = m_p2DA->GetINT(i, 5);
            int32_t nVal1 = m_p2DA->GetINT(i, 1);

            sName = sPrefixA + CExoString(nOutIdx);
            BindControlA(&m_listA[nOutIdx], &sName, 1);
            m_listA[nOutIdx].m_text.SetStrRef(nCol4);
            m_listA[nOutIdx].SetVal4C(nVal5);
            RegisterCallback(0x5, this, &g_cb5);

            sName = sPrefixB + CExoString(nOutIdx);
            BindControlB(&m_listB[nOutIdx], &sName, 1);
            m_listB[nOutIdx].m_text.SetText(CExoString(nVal1));

            if (nOutIdx == 0) {
                m_defaultColor1494 = m_listB[0].m_defaultColor;
            }
            if (nPlayerVal >= nVal1) {
                m_listA[nOutIdx].m_text.SetColor(&CColor3(0.91f, 0.91f, 0.91f));
                m_listB[nOutIdx].m_text.SetColor(&CColor3(0.91f, 0.91f, 0.91f));
            } else {
                m_listA[nOutIdx].m_text.SetColor(&m_defaultColor1494);
                m_listB[nOutIdx].m_text.SetColor(&m_defaultColor1494);
            }
            ++nOutIdx;
        }
    }
}
