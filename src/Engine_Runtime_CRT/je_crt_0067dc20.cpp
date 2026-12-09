// Function: je_crt_0067dc20
// Address:  0x0067dc20 (642 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:08:14.489Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067dc20
/*
 * Notes:
 * Destructor sub_0067dc20::~sub_0067dc20 (0x0067dc20, 642 bytes) performs full teardown of the resource/model container. It invokes PreCleanup(), then if m_pData is non-null it deletes and nulls every entry in m_pData->arr44 and clears the array, then iterates m_pData->arr38: for each Entry38 with a valid pSubObj it frees pSubObj->pData18 when field14 != 0, deletes pSubObj itself when m_nState == -1, and deletes the Entry38 before clearing arr38 and deleting m_pData. Useful for mods troubleshooting memory leaks or lifecycle ownership of sub-objects.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

template <typename T>
struct ExoArrayList {
    int32_t num;
    int32_t GetNum() const { return num; }
    int32_t array_size;
    T *element;

    T &operator[](int32_t idx) {
        if (idx < 0 || idx >= num) {
            g_pAssertSystem->logger->Report(0x72b, g_szAssertFile, 0);
        }
        return element[idx];
    }

    void Clear() {
        if (element != 0) {
            delete[] element;
            element = 0;
            array_size = 0;
        }
        num = 0;
    }
};

struct SubObj {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint8_t *pData18;

    ~SubObj();
};

struct Entry38 {
    SubObj *pSubObj;
};

struct Entry44 {
    uint32_t data;
};

struct InnerData {
    uint8_t pad00[0x38];
    ExoArrayList<Entry38 *> arr38;
    ExoArrayList<Entry44 *> arr44;

    ~InnerData();
};

struct Member10 {
    uint32_t data;
    ~Member10();
};

struct sub_0067dc20 {
    uint32_t m_field00;
    int32_t m_nState;
    InnerData *m_pData;
    uint32_t m_field0c;
    Member10 m_member10;

    void PreCleanup();
    ~sub_0067dc20();
};

sub_0067dc20::~sub_0067dc20() {
    PreCleanup();
    if (m_pData != 0) {
        for (int32_t i = 0; i < m_pData->arr44.GetNum(); ++i) {
            if (m_pData->arr44[i] != 0) {
                delete m_pData->arr44[i];
                m_pData->arr44[i] = 0;
            }
        }
        m_pData->arr44.Clear();

        for (int32_t i = 0; i < m_pData->arr38.GetNum(); ++i) {
            Entry38 *pEntry = m_pData->arr38[i];
            if (pEntry != 0 && pEntry->pSubObj != 0) {
                if (pEntry->pSubObj->field14 != 0) {
                    delete[] pEntry->pSubObj->pData18;
                    pEntry->pSubObj->pData18 = 0;
                    pEntry->pSubObj->field14 = 0;
                }
                if (m_nState == -1) {
                    if (pEntry->pSubObj != 0) {
                        delete pEntry->pSubObj;
                        pEntry->pSubObj = 0;
                    }
                }
            }
            if (m_pData->arr38[i] != 0) {
                delete m_pData->arr38[i];
                m_pData->arr38[i] = 0;
            }
        }
        m_pData->arr38.Clear();

        delete m_pData;
        m_pData = 0;
    }
}
