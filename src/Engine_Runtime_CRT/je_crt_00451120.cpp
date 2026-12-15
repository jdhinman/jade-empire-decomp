// Function: je_crt_00451120
// Address:  0x00451120 (1346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:05:27.081Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451120
/*
 * Notes:
 * AppearanceLoader::LoadAppearanceRow (0x00451120) resolves an appearance/variant 2DA row (either explicitly provided or selected by group ID from 2DA tables 3 and 4) and applies the resulting model ResRef to channel 0xFE of the attached ModelController.
 * 
 * Parameters & Layout:
 * - this (AppearanceLoader*, ecx): m_pModel (+0x00, ModelController*), m_nBaseRow (+0x04), m_nCurrentRow (+0x08), m_nForceReload (+0x0C), m_nFlags (+0x5C).
 * - rowIndex (int32_t): Target row in 2DA table 4, or < 0 to auto-select from the group ID stored in table 3 at m_nBaseRow.
 * - bRandom (int32_t): When non-zero and rowIndex < 0, counts all rows in table 4 matching groupId and chooses pick = GetRandomValue() % matchCount (or -1 if none).
 * 
 * Algorithm & Side Effects:
 * 1. If rowIndex < 0, reads groupId from table 3 (m_nBaseRow). If groupId > 0, scans table 4 to select either the first matching row (!bRandom) or the randomly chosen matchIdx == pick, setting rowIndex = -1 if no match is found.
 * 2. If rowIndex >= 0 and (m_nForceReload != 0 || m_nCurrentRow != rowIndex), clears m_nForceReload, reads the ResRef string from table 4, resets model channel 0xFE (vfn_4c), and loads the ResRef (vfn_18).
 * 3. On load success, plays the default/empty action (vfn_64), updates m_nCurrentRow, ORs the row's flags column into m_nFlags (+0x5C), and returns 1.
 * 4. On load failure, formats an error message into a 512-byte stack buffer (reporting either the ResRef name or row index), calls g_pAssertSystem->GetLogger()->Report(0x1FA, file, buf), and returns 0.
 * 5. When no reload is needed, invokes m_pModel->vfn_64(0, 1, "", 0xFE) and returns 1.
 * 
 * Codegen Details:
 * Uses a 0x240-byte SEH + /GS stack frame with buf[512] declared at function top. Inline AssertSystem::GetLogger() combined with void FormatBuffer produces exact ebx/ebp register coloring (this in ebx, zero/counter in ebp) across all 357 instructions.
 */

#include "je_common.h"

struct AssertLogger {
    int32_t Report(int32_t line, const char *file, const char *msg);
};
struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
    AssertLogger *GetLogger() { return logger; }
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertFile2[];
extern const char g_szColGroup[];
extern const char g_szColMatch[];
extern const char g_szColResRef[];
extern const char g_szColFlags[];
extern const char g_szEmpty[];
extern const char g_szErrResRef[];
extern const char g_szErrRow[];

extern "C" int32_t GetRandomValue();
extern "C" int32_t CompareStrings(const char *a, const char *b);
extern "C" void FormatBuffer(char *buf, uint32_t size, const char *fmt, ...);

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    ExoString();
    ExoString(const char *src);
    ~ExoString();
};

struct ResRef {
    char m_resRef[16];
    ResRef();
    ResRef(const char *src);
    ResRef operator=(const ExoString &str);
    const char *GetStr();
};

struct TwoDARows {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual int32_t GetRowCount();
};

struct TwoDATable {
    uint32_t pad[7];
    TwoDARows m_rows;

    int32_t GetINTEntry(int32_t row, const ExoString &col, int32_t *outVal);
    int32_t GetCExoStringEntry(int32_t row, const ExoString &col, ExoString *outVal);
};

struct TwoDAList {
    uint32_t pad00;
    int32_t m_nCount;
    uint32_t pad08;
    TwoDATable **m_pItems;
    inline TwoDATable *operator[](int32_t index) {
        if (m_nCount <= index) {
            g_pAssertSystem->GetLogger()->Report(0x72b, g_szAssertFile, 0);
        }
        return m_pItems[index];
    }
};

struct TwoDAManager {
    TwoDAList *m_pList;
};

extern TwoDAManager *g_pTwoDAManager;

struct ModelController {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual int32_t vfn_18(ResRef resRef, int32_t channel);
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c(int32_t channel);
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64(int32_t a, int32_t b, ResRef resRef, int32_t channel);
};

struct AppearanceLoader {
    ModelController *m_pModel;
    int32_t m_nBaseRow;
    int32_t m_nCurrentRow;
    int32_t m_nForceReload;
    uint32_t pad10[19];
    uint32_t m_nFlags;

    int32_t LoadAppearanceRow(int32_t rowIndex, int32_t bRandom);
};

int32_t AppearanceLoader::LoadAppearanceRow(int32_t rowIndex, int32_t bRandom) {
    ResRef resRef;
    ExoString str;
    char buf[512];
    int32_t groupId;
    int32_t rowGroupId;
    if (rowIndex < 0) {
        (*g_pTwoDAManager->m_pList)[3]->GetINTEntry(m_nBaseRow, g_szColGroup, &groupId);
        if (groupId > 0) {
            int32_t matchCount = 0;
            int32_t pick = 0;
            if (bRandom) {
                for (int32_t i = 0; i < (*g_pTwoDAManager->m_pList)[4]->m_rows.GetRowCount(); i++) {
                    (*g_pTwoDAManager->m_pList)[4]->GetINTEntry(i, g_szColMatch, &rowGroupId);
                    if (groupId == rowGroupId) {
                        matchCount++;
                    }
                }
                if (matchCount > 0) {
                    pick = GetRandomValue() % matchCount;
                } else {
                    pick = -1;
                }
            }
            int32_t matchIdx = 0;
            for (rowIndex = 0; rowIndex < (*g_pTwoDAManager->m_pList)[4]->m_rows.GetRowCount(); rowIndex++) {
                (*g_pTwoDAManager->m_pList)[4]->GetINTEntry(rowIndex, g_szColMatch, &rowGroupId);
                if (groupId == rowGroupId) {
                    if (!bRandom || matchIdx == pick) {
                        break;
                    }
                    matchIdx++;
                }
            }
            if (rowIndex == (*g_pTwoDAManager->m_pList)[4]->m_rows.GetRowCount()) {
                rowIndex = -1;
            }
        }
    }
    if (rowIndex >= 0 && (m_nForceReload != 0 || m_nCurrentRow != rowIndex)) {
        m_nForceReload = 0;
        (*g_pTwoDAManager->m_pList)[4]->GetCExoStringEntry(rowIndex, g_szColResRef, &str);
        resRef = str;
        m_pModel->vfn_4c(0xfe);
        if (resRef.GetStr() != 0 && m_pModel->vfn_18(resRef, 0xfe) != 0) {
            m_pModel->vfn_64(0, 1, g_szEmpty, 0xfe);
            m_nCurrentRow = rowIndex;
            if (rowIndex >= 0) {
                int32_t flags = 0;
                (*g_pTwoDAManager->m_pList)[4]->GetINTEntry(m_nCurrentRow, g_szColFlags, &flags);
                m_nFlags |= flags;
            }
            return 1;
        } else {
            if (resRef.GetStr() != 0 && CompareStrings(resRef.GetStr(), g_szEmpty) != 0) {
                FormatBuffer(buf, 512, g_szErrResRef, resRef.GetStr());
            } else {
                FormatBuffer(buf, 512, g_szErrRow, rowIndex);
                buf[511] = '\0';
            }
            g_pAssertSystem->GetLogger()->Report(0x1fa, g_szAssertFile2, buf);
            return 0;
        }
    }
    m_pModel->vfn_64(0, 1, g_szEmpty, 0xfe);
    return 1;
}
