// Function: je_render_005dcbd0
// Address:  0x005dcbd0 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:27:59.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dcbd0
/*
 * Notes:
 * ### Overview
 * `sub_005dcbd0` (`CTextRun::CTextRun`) constructs a D3D9 Aurora text-rendering run object (called from `sub_005dd800`). It resolves the requested font ID, converts the input UTF-8 string (`sText`) into a heap-allocated UTF-16 wide buffer via Win32 `MultiByteToWideChar(CP_UTF8, ...)`, stores its 3-component position/color vector, and timestamps the run.
 * 
 * ### Initialization Flow
 * 1. Constructs `CBase` (EH `trylevel 0`), zeroes `m_v20` (`+0x20..+0x2B`) and two `0x0C`-byte dynamic array lists `m_a30` (`+0x30`) and `m_a3C` (`+0x3C`, `trylevel 2`).
 * 2. Resolves `m_nFontId` (`+0x1C`): `-1` if `sFont == NULL`, else `g_pFontMgr->LoadFont(sFont)` (`sub_00647890`).
 * 3. Queries UTF-16 length `m_nLen = MultiByteToWideChar(65001, 0, sText, -1, m_wsText, 0)`, allocates `m_wsText = new uint16_t[m_nLen]`, converts `sText` into `m_wsText`, and null-terminates `m_wsText[m_nLen - 1] = 0`.
 * 4. Stores `(a3, a4, a5)` into `m_v20`, sets `m_w48 = 0xFFFF`, `m_b4A = 9`, zeroes `m_n04..m_n10`, stores `m_f14 = GetTime()` (`sub_005ff870`), increments the font refcount (`sub_00647840`), and resets `m_a30.m_nNum` and `m_a3C.m_nNum` to `0`.
 * 
 * ### Modding Notes
 * - `CP_UTF8` (`0xFDE9` = `65001`) confirms that Jade Empire's D3D9 text renderer decodes UTF-8 strings directly to UTF-16 at run creation time.
 */

#include "je_common.h"

extern "C" __declspec(dllimport) int32_t __stdcall MultiByteToWideChar(
    uint32_t CodePage, uint32_t dwFlags, const char* lpMultiByteStr,
    int32_t cbMultiByte, uint16_t* lpWideCharStr, int32_t cchWideChar);

extern "C" float GetTime();

struct CFontMgr {
    int32_t LoadFont(const char* sFont);
    void AddRef(int32_t nFontId);
};

extern CFontMgr* g_pFontMgr;

struct CZero3 {
    int32_t x, y, z;
    CZero3() : x(0), y(0), z(0) {}
};

struct CArrayPlain {
    void* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CArrayPlain() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CArrayPlain();
};

class CBase {
public:
    CBase() {}
    virtual ~CBase();
};

class CTextRun : public CBase {
public:
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
    int32_t m_n10;
    float m_f14;
    uint16_t* m_wsText;
    int32_t m_nFontId;
    CZero3 m_v20;
    int32_t m_nLen;
    CArrayPlain m_a30;
    CArrayPlain m_a3C;
    uint16_t m_w48;
    uint8_t m_b4A;

    CTextRun(const char* sText, const char* sFont, int32_t a3, int32_t a4, int32_t a5);
    virtual ~CTextRun();
};

CTextRun::CTextRun(const char* sText, const char* sFont, int32_t a3, int32_t a4, int32_t a5) {
    if (sFont == 0) {
        m_nFontId = -1;
    } else {
        m_nFontId = g_pFontMgr->LoadFont(sFont);
    }
    m_nLen = MultiByteToWideChar(65001, 0, sText, -1, m_wsText, 0);
    m_wsText = new uint16_t[m_nLen];
    MultiByteToWideChar(65001, 0, sText, -1, m_wsText, m_nLen);
    m_wsText[m_nLen - 1] = 0;
    m_v20.x = a3;
    m_v20.y = a4;
    m_v20.z = a5;
    m_w48 = 0xffff;
    m_b4A = 9;
    m_n04 = 0;
    m_n08 = 0;
    m_n0C = 0;
    m_n10 = 0;
    m_f14 = GetTime();
    g_pFontMgr->AddRef(m_nFontId);
    m_a30.m_nNum = 0;
    m_a3C.m_nNum = 0;
}
