// Function: je_render_005baa00
// Address:  0x005baa00 (4249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-02T23:57:59.737Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005baa00
/*
 * Notes:
 * Aurora Engine ASCII MDL emitter node property parser (CEmitterNode::sub_005baa00) in Aurora_Renderer_D3D9.cpp (Jade Empire: Special Edition, MSVC .NET 2003). Calling convention is __thiscall (this in ECX, 1 stack arg const char* pLine, ret 0x4, sub esp 0x5c with VC7.1 /GS stack cookie guarding char szBlend[64]). Parses 82 emitter node keywords via case-insensitive comparison against GetMdlToken(pLine). First parses two string fields at this+0xbc and this+0xdc via sscanf("%s") with empty-string fallback on failure. When g_bSkipEmitterFlags is false, parses 11 boolean flags, 2 uint32_t flag/mode fields, and szBlend[64], invoking 14 emitter setter methods and mapping blend modes (Normal, Punch-Through, Lighten) to SetBlendA/SetBlendB. Then parses a uint16_t field at this+0xf4, 65 additional scalar/string/Vector3 properties (this+0xf6..0x1d8), and delegates to ParseBaseNode(pLine).
 */

#include "je_common.h"

extern const char* __cdecl GetMdlToken(const char* pLine);
extern int32_t __cdecl CompareMdlToken(const char* pExpected, const char* pActual);
extern int32_t __cdecl SscanfMdl(const char* pStr, const char* pFmt, ...);
extern void __cdecl ParseMdlBool(const char* pStr, uint8_t* pOut);
extern void __cdecl ParseMdlUint(const char* pStr, uint32_t* pOut);
extern void __cdecl ParseMdlField(const char* pStr, void* pOut);

extern uint8_t g_bSkipEmitterFlags;

struct CEmitterNode {
    uint8_t m_raw[0x1e0];

    void SetFlag0(); void SetFlag1(); void SetFlag2(); void SetFlag3();
    void SetFlag4(); void SetFlag5(); void SetFlag6(); void SetFlag7();
    void SetFlag8(); void SetFlag9(); void SetFlag10(); void SetFlag11();
    void SetFlag12(); void SetFlag13();
    void SetBlendA(int32_t nVal);
    void SetBlendB(int32_t nVal);
    void ParseBaseNode(const char* pLine);

    void sub_005baa00(const char* pLine);
};

void CEmitterNode::sub_005baa00(const char* pLine) {
    uint8_t b12 = 0;
    uint32_t n20 = 0;
    uint8_t b1b = 0;
    uint8_t b14 = 0;
    uint8_t b1a = 0;
    uint32_t n1c = 0;
    uint8_t b16 = 0;
    uint8_t b19 = 0;
    uint8_t b18 = 0;
    uint8_t b11 = 0;
    uint8_t b13 = 0;
    uint8_t b15 = 0;
    uint8_t b17 = 0;
    char szBlend[64];
    szBlend[0] = 0;
    int32_t n24;

    if (!CompareMdlToken("kw_00", GetMdlToken(pLine))) {
        char* pDst = (char*)&m_raw[0xbc];
        if (!SscanfMdl(pLine + 0x7, "%s", pDst)) {
            pDst[0] = 0;
        }
    }
    if (!CompareMdlToken("kw_01", GetMdlToken(pLine))) {
        char* pDst = (char*)&m_raw[0xdc];
        if (!SscanfMdl(pLine + 0x9, "%s", pDst)) {
            pDst[0] = 0;
        }
    }
    if (!g_bSkipEmitterFlags) {
        if (!CompareMdlToken("kw_02", GetMdlToken(pLine))) ParseMdlBool(pLine + 0x3, &b12);
        if (!CompareMdlToken("kw_03", GetMdlToken(pLine))) ParseMdlUint(pLine + 0x7, &n20);
        if (!CompareMdlToken("kw_04", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xe, &b1b);
        if (!CompareMdlToken("kw_05", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xa, &b14);
        if (!CompareMdlToken("kw_06", GetMdlToken(pLine))) ParseMdlBool(pLine + 0x6, &b1a);
        if (!CompareMdlToken("kw_07", GetMdlToken(pLine))) ParseMdlUint(pLine + 0x6, &n1c);
        if (!CompareMdlToken("kw_08", GetMdlToken(pLine))) ParseMdlBool(pLine + 0x7, &b16);
        if (!CompareMdlToken("kw_09", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xa, &b19);
        if (!CompareMdlToken("kw_10", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xd, &b18);
        if (!CompareMdlToken("kw_11", GetMdlToken(pLine))) ParseMdlBool(pLine + 0x5, &b11);
        if (!CompareMdlToken("kw_12", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xc, &b13);
        if (!CompareMdlToken("kw_13", GetMdlToken(pLine))) ParseMdlBool(pLine + 0xd, &b15);
        if (!CompareMdlToken("kw_14", GetMdlToken(pLine))) ParseMdlBool(pLine + 0x15, &b17);
        if (!CompareMdlToken("kw_15", GetMdlToken(pLine))) {
            if (!SscanfMdl(pLine + 0x8, "%s", szBlend)) {
                szBlend[0] = 0;
            }
        }
        if (b12) SetFlag0();
        if (n20 == 1) SetFlag1();
        if (b1b) SetFlag2();
        if (b14) SetFlag3();
        if (b1a) SetFlag4();
        if (n1c & 1) SetFlag5();
        if (n1c & 2) SetFlag6();
        if (b16) SetFlag7();
        if (b19) SetFlag8();
        if (b18) SetFlag9();
        if (b11) SetFlag10();
        if (b13) SetFlag11();
        if (b15) SetFlag12();
        if (b17) SetFlag13();
        if (!CompareMdlToken(szBlend, "Normal")) {
            SetBlendA(0);
            SetBlendB(0);
        } else if (!CompareMdlToken(szBlend, "Punch-Through")) {
            SetBlendA(1);
            SetBlendB(0);
        } else if (!CompareMdlToken(szBlend, "Lighten")) {
            SetBlendA(0);
            SetBlendB(1);
        }
    }
    szBlend[0] = 0;
    if (!CompareMdlToken("kw_16", GetMdlToken(pLine))) {
        SscanfMdl(pLine + 0xb, "%d", &n24);
        *(uint16_t*)&m_raw[0xf4] = (uint16_t)n24;
    }
    if (!CompareMdlToken("kw_17", GetMdlToken(pLine))) ParseMdlField(pLine + 0x9, &m_raw[0x58]);
    if (!CompareMdlToken("kw_18", GetMdlToken(pLine))) { char* p = (char*)&m_raw[0x5c]; if (!SscanfMdl(pLine + 0x6, "%s", p)) p[0] = 0; }
    if (!CompareMdlToken("kw_19", GetMdlToken(pLine))) { char* p = (char*)&m_raw[0x7c]; if (!SscanfMdl(pLine + 0x6, "%s", p)) p[0] = 0; }
    if (!CompareMdlToken("kw_20", GetMdlToken(pLine))) { char* p = (char*)&m_raw[0x9c]; if (!SscanfMdl(pLine + 0x5, "%s", p)) p[0] = 0; }
    if (!CompareMdlToken("kw_21", GetMdlToken(pLine))) ParseMdlField(pLine + 0x5, &m_raw[0x50]);
    if (!CompareMdlToken("kw_22", GetMdlToken(pLine))) ParseMdlField(pLine + 0x5, &m_raw[0x54]);
    if (!CompareMdlToken("kw_23", GetMdlToken(pLine))) ParseMdlField(pLine + 0x4, &m_raw[0xf0]);
    if (!CompareMdlToken("kw_24", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x3c]);
    if (!CompareMdlToken("kw_25", GetMdlToken(pLine))) ParseMdlField(pLine + 0xb, &m_raw[0xec]);
    if (!CompareMdlToken("kw_26", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x40]);
    if (!CompareMdlToken("kw_27", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x44]);
    if (!CompareMdlToken("kw_28", GetMdlToken(pLine))) ParseMdlField(pLine + 0x10, &m_raw[0xf6]);
    if (!CompareMdlToken("kw_29", GetMdlToken(pLine))) ParseMdlField(pLine + 0xd, &m_raw[0xf8]);
    if (!CompareMdlToken("kw_30", GetMdlToken(pLine))) SscanfMdl(pLine + 0x16, "%f", &m_raw[0xfc]);
    if (!CompareMdlToken("kw_31", GetMdlToken(pLine))) ParseMdlField(pLine + 0xb, &m_raw[0x48]);
    if (!CompareMdlToken("kw_32", GetMdlToken(pLine))) ParseMdlField(pLine + 0x12, &m_raw[0x4c]);
    if (!CompareMdlToken("kw_33", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x100]);
    if (!CompareMdlToken("kw_34", GetMdlToken(pLine))) SscanfMdl(pLine + 0x8, "%f", &m_raw[0x104]);
    if (!CompareMdlToken("kw_35", GetMdlToken(pLine))) SscanfMdl(pLine + 0x8, "%f", &m_raw[0x108]);
    if (!CompareMdlToken("kw_36", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x10c]);
    if (!CompareMdlToken("kw_37", GetMdlToken(pLine))) SscanfMdl(pLine + 0x7, "%f", &m_raw[0x110]);
    if (!CompareMdlToken("kw_38", GetMdlToken(pLine))) SscanfMdl(pLine + 0x7, "%f", &m_raw[0x114]);
    if (!CompareMdlToken("kw_39", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x118]);
    if (!CompareMdlToken("kw_40", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x11c]);
    if (!CompareMdlToken("kw_41", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x120]);
    if (!CompareMdlToken("kw_42", GetMdlToken(pLine))) SscanfMdl(pLine + 0xc, "%f", &m_raw[0x124]);
    if (!CompareMdlToken("kw_43", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x128]);
    if (!CompareMdlToken("kw_44", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x12c]);
    if (!CompareMdlToken("kw_45", GetMdlToken(pLine))) { Vector3* v = (Vector3*)&m_raw[0x130]; SscanfMdl(pLine + 0xa, "%f %f %f", &v->x, &v->y, &v->z); }
    if (!CompareMdlToken("kw_46", GetMdlToken(pLine))) { Vector3* v = (Vector3*)&m_raw[0x148]; SscanfMdl(pLine + 0x8, "%f %f %f", &v->x, &v->y, &v->z); }
    if (!CompareMdlToken("kw_47", GetMdlToken(pLine))) { Vector3* v = (Vector3*)&m_raw[0x13c]; SscanfMdl(pLine + 0x8, "%f %f %f", &v->x, &v->y, &v->z); }
    if (!CompareMdlToken("kw_48", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x154]);
    if (!CompareMdlToken("kw_49", GetMdlToken(pLine))) SscanfMdl(pLine + 0x8, "%f", &m_raw[0x158]);
    if (!CompareMdlToken("kw_50", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x15c]);
    if (!CompareMdlToken("kw_51", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x160]);
    if (!CompareMdlToken("kw_52", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x164]);
    if (!CompareMdlToken("kw_53", GetMdlToken(pLine))) SscanfMdl(pLine + 0x4, "%f", &m_raw[0x168]);
    if (!CompareMdlToken("kw_54", GetMdlToken(pLine))) SscanfMdl(pLine + 0x3, "%f", &m_raw[0x16c]);
    if (!CompareMdlToken("kw_55", GetMdlToken(pLine))) SscanfMdl(pLine + 0x4, "%f", &m_raw[0x174]);
    if (!CompareMdlToken("kw_56", GetMdlToken(pLine))) SscanfMdl(pLine + 0x7, "%f", &m_raw[0x178]);
    if (!CompareMdlToken("kw_57", GetMdlToken(pLine))) SscanfMdl(pLine + 0x4, "%f", &m_raw[0x170]);
    if (!CompareMdlToken("kw_58", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x17c]);
    if (!CompareMdlToken("kw_59", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x180]);
    if (!CompareMdlToken("kw_60", GetMdlToken(pLine))) SscanfMdl(pLine + 0xb, "%f", &m_raw[0x184]);
    if (!CompareMdlToken("kw_61", GetMdlToken(pLine))) SscanfMdl(pLine + 0x7, "%f", &m_raw[0x188]);
    if (!CompareMdlToken("kw_62", GetMdlToken(pLine))) SscanfMdl(pLine + 0x6, "%f", &m_raw[0x18c]);
    if (!CompareMdlToken("kw_63", GetMdlToken(pLine))) SscanfMdl(pLine + 0x9, "%f", &m_raw[0x190]);
    if (!CompareMdlToken("kw_64", GetMdlToken(pLine))) SscanfMdl(pLine + 0x8, "%f", &m_raw[0x194]);
    if (!CompareMdlToken("kw_65", GetMdlToken(pLine))) SscanfMdl(pLine + 0x5, "%f", &m_raw[0x198]);
    if (!CompareMdlToken("kw_66", GetMdlToken(pLine))) SscanfMdl(pLine + 0x5, "%f", &m_raw[0x19c]);
    if (!CompareMdlToken("kw_67", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x1a0]);
    if (!CompareMdlToken("kw_68", GetMdlToken(pLine))) SscanfMdl(pLine + 0xe, "%f", &m_raw[0x1a4]);
    if (!CompareMdlToken("kw_69", GetMdlToken(pLine))) SscanfMdl(pLine + 0xf, "%f", &m_raw[0x1a8]);
    if (!CompareMdlToken("kw_70", GetMdlToken(pLine))) SscanfMdl(pLine + 0xe, "%f", &m_raw[0x1ac]);
    if (!CompareMdlToken("kw_71", GetMdlToken(pLine))) SscanfMdl(pLine + 0xf, "%f", &m_raw[0x1b0]);
    if (!CompareMdlToken("kw_72", GetMdlToken(pLine))) SscanfMdl(pLine + 0xf, "%f", &m_raw[0x1b4]);
    if (!CompareMdlToken("kw_73", GetMdlToken(pLine))) SscanfMdl(pLine + 0x12, "%f", &m_raw[0x1b8]);
    if (!CompareMdlToken("kw_74", GetMdlToken(pLine))) SscanfMdl(pLine + 0xa, "%f", &m_raw[0x1bc]);
    if (!CompareMdlToken("kw_75", GetMdlToken(pLine))) SscanfMdl(pLine + 0xd, "%f", &m_raw[0x1c0]);
    if (!CompareMdlToken("kw_76", GetMdlToken(pLine))) SscanfMdl(pLine + 0xf, "%f", &m_raw[0x1c4]);
    if (!CompareMdlToken("kw_77", GetMdlToken(pLine))) SscanfMdl(pLine + 0xe, "%f", &m_raw[0x1c8]);
    if (!CompareMdlToken("kw_78", GetMdlToken(pLine))) SscanfMdl(pLine + 0xd, "%f", &m_raw[0x1cc]);
    if (!CompareMdlToken("kw_79", GetMdlToken(pLine))) SscanfMdl(pLine + 0xd, "%f", &m_raw[0x1d0]);
    if (!CompareMdlToken("kw_80", GetMdlToken(pLine))) ParseMdlField(pLine + 0x8, &m_raw[0x1d4]);
    if (!CompareMdlToken("kw_81", GetMdlToken(pLine))) ParseMdlField(pLine + 0xe, &m_raw[0x1d8]);
    ParseBaseNode(pLine);
}
