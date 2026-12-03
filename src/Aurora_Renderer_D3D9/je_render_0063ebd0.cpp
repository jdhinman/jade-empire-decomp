// Function: je_render_0063ebd0
// Address:  0x0063ebd0 (6197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-02T23:48:57.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063ebd0
/*
 * Notes:
 * Aurora Engine D3D9 shader manager initialization method (CShaderManager::sub_0063ebd0) in Aurora_Renderer_D3D9.cpp (Jade Empire: Special Edition, MSVC .NET 2003). Calling convention is __thiscall (this in ECX, 0 stack args, sub esp 0x8c with VC7.1 /GS stack cookie for the 128-byte szPath buffer). Early-returns if m_bInitialized (this+0xf8) is nonzero. Checks GPU shader model >= 2 via g_pRendererCaps+0x541 and an override config flag, then allocates and registers 62 ShaderObj instances (0x5c bytes each, non-throwing constructor) into m_apShaders[0..61] and m_aShaders (CExoArrayList<ShaderObj*> at this+0xfc with const-ref Add() doubling capacity from 8). Finally hoists m_aShaders.m_pData and loops over all registered shaders using sprintf/fopen/fseek/ftell/malloc/fread/fclose, logging errors via __declspec(dllimport) OutputDebugStringA with early-continue, compiling each shader binary via ShaderObj::Compile, and setting m_bInitialized = 1.
 */

#include "je_common.h"
#include <stdio.h>
#include <stdlib.h>

struct ShaderObj {
    uint8_t m_pad0[0x1c];
    char m_szFile[0x40];

    ShaderObj(const char* pName, const char* pVS, const char* pPS, int32_t a4, int32_t a5, int32_t a6) throw();
    void Compile(void* pBuf, int32_t nSize);
}; // 0x5c bytes

struct ShaderArray {
    ShaderObj** m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nNewAlloc);
    inline void Add(ShaderObj* const& pItem) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nCount] = pItem;
        m_nCount += 1;
    }
};

struct RendererCaps {
    uint8_t m_pad0[0x541];
    uint8_t m_nShaderVer;
};

extern RendererCaps* g_pRendererCaps;
extern int32_t __cdecl ReadConfigInt(const char* pSec, const char* pKey, int32_t a3, int32_t a4, int32_t a5);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* pStr);

struct CShaderManager {
    ShaderObj* m_apShaders[62];
    uint8_t m_bInitialized;
    uint8_t m_padF9[3];
    ShaderArray m_aShaders;

    void sub_0063ebd0();
};

void CShaderManager::sub_0063ebd0() {
    if (m_bInitialized != 0) {
        return;
    }
    bool bUseSM2 = (g_pRendererCaps->m_nShaderVer >= 2);
    if (ReadConfigInt("Graphics", "ForceSM1", 0, 0, 1) != 0) {
        bUseSM2 = false;
    }
    m_apShaders[0] = new ShaderObj("sh_00", "vs_00", "ps_00", 1, 1, 0);
    m_aShaders.Add(m_apShaders[0]);
    m_apShaders[1] = new ShaderObj("sh_01", "vs_01", "ps_01", 1, 1, 0);
    m_aShaders.Add(m_apShaders[1]);
    m_apShaders[14] = new ShaderObj("sh_02", "vs_02", "ps_02", 1, 1, 0);
    m_aShaders.Add(m_apShaders[14]);
    m_apShaders[2] = new ShaderObj("sh_03", "vs_03", "ps_03", 1, 1, 0);
    m_aShaders.Add(m_apShaders[2]);
    m_apShaders[3] = new ShaderObj("sh_04", "vs_04", "ps_04", 1, 0, 0);
    m_aShaders.Add(m_apShaders[3]);
    m_apShaders[6] = new ShaderObj("sh_05", "vs_05", "ps_05", 1, 1, 0);
    m_aShaders.Add(m_apShaders[6]);
    m_apShaders[7] = new ShaderObj("sh_06", "vs_06", "ps_06", 1, 0, 0);
    m_aShaders.Add(m_apShaders[7]);
    m_apShaders[4] = new ShaderObj("sh_07", "vs_07", "ps_07", 0, 0, 0);
    m_aShaders.Add(m_apShaders[4]);
    m_apShaders[5] = new ShaderObj("sh_08", "vs_08", "ps_08", 1, 1, 0);
    m_aShaders.Add(m_apShaders[5]);
    m_apShaders[8] = new ShaderObj("sh_09", "vs_09", "ps_09", 1, 1, 0);
    m_aShaders.Add(m_apShaders[8]);
    m_apShaders[9] = new ShaderObj("sh_10", "vs_10", "ps_10", 1, 1, 0);
    m_aShaders.Add(m_apShaders[9]);
    m_apShaders[13] = new ShaderObj("sh_11", "vs_11", bUseSM2 ? "ps2_11" : "ps1_11", 1, 1, 0);
    m_aShaders.Add(m_apShaders[13]);
    m_apShaders[10] = new ShaderObj("sh_12", "vs_12", "ps_12", 1, 1, 0);
    m_aShaders.Add(m_apShaders[10]);
    m_apShaders[11] = new ShaderObj("sh_13", "vs_13", "ps_13", 1, 1, 0);
    m_aShaders.Add(m_apShaders[11]);
    m_apShaders[12] = new ShaderObj("sh_14", "vs_14", "ps_14", 1, 1, 0);
    m_aShaders.Add(m_apShaders[12]);
    m_apShaders[15] = new ShaderObj("sh_15", "vs_15", "ps_15", 1, 0, 0);
    m_aShaders.Add(m_apShaders[15]);
    m_apShaders[16] = new ShaderObj("sh_16", "vs_16", "ps_16", 1, 0, 0);
    m_aShaders.Add(m_apShaders[16]);
    m_apShaders[17] = new ShaderObj("sh_17", "vs_17", "ps_17", 1, 0, 0);
    m_aShaders.Add(m_apShaders[17]);
    m_apShaders[18] = new ShaderObj("sh_18", "vs_18", "ps_18", 1, 0, 0);
    m_aShaders.Add(m_apShaders[18]);
    m_apShaders[19] = new ShaderObj("sh_19", "vs_19", "ps_19", 1, 0, 0);
    m_aShaders.Add(m_apShaders[19]);
    m_apShaders[20] = new ShaderObj("sh_20", "vs_20", "ps_20", 1, 0, 0);
    m_aShaders.Add(m_apShaders[20]);
    m_apShaders[21] = new ShaderObj("sh_21", "vs_21", "ps_21", 0, 0, 0);
    m_aShaders.Add(m_apShaders[21]);
    m_apShaders[22] = new ShaderObj("sh_22", "vs_22", "ps_22", 0, 0, 0);
    m_aShaders.Add(m_apShaders[22]);
    m_apShaders[23] = new ShaderObj("sh_23", "vs_23", "ps_23", 1, 0, 0);
    m_aShaders.Add(m_apShaders[23]);
    m_apShaders[24] = new ShaderObj("sh_24", "vs_24", "ps_24", 1, 0, 0);
    m_aShaders.Add(m_apShaders[24]);
    m_apShaders[25] = new ShaderObj("sh_25", "vs_25", "ps_25", 1, 0, 0);
    m_aShaders.Add(m_apShaders[25]);
    m_apShaders[26] = new ShaderObj("sh_26", "vs_26", "ps_26", 1, 0, 0);
    m_aShaders.Add(m_apShaders[26]);
    m_apShaders[27] = new ShaderObj("sh_27", "vs_27", "ps_27", 1, 0, 0);
    m_aShaders.Add(m_apShaders[27]);
    m_apShaders[28] = new ShaderObj("sh_28", "vs_28", "ps_28", 1, 0, 0);
    m_aShaders.Add(m_apShaders[28]);
    m_apShaders[29] = new ShaderObj("sh_29", "vs_29", "ps_29", 1, 1, 0);
    m_aShaders.Add(m_apShaders[29]);
    m_apShaders[38] = new ShaderObj("sh_30", "vs_30", "ps_30", 1, 1, 0);
    m_aShaders.Add(m_apShaders[38]);
    m_apShaders[30] = new ShaderObj("sh_31", "vs_31", "ps_31", 1, 1, 0);
    m_aShaders.Add(m_apShaders[30]);
    m_apShaders[39] = new ShaderObj("sh_32", "vs_32", "ps_32", 1, 1, 0);
    m_aShaders.Add(m_apShaders[39]);
    m_apShaders[31] = new ShaderObj("sh_33", "vs_33", "ps_33", 1, 1, 0);
    m_aShaders.Add(m_apShaders[31]);
    m_apShaders[32] = new ShaderObj("sh_34", "vs_34", "ps_34", 1, 0, 0);
    m_aShaders.Add(m_apShaders[32]);
    m_apShaders[33] = new ShaderObj("sh_35", "vs_35", "ps_35", 0, 0, 0);
    m_aShaders.Add(m_apShaders[33]);
    m_apShaders[34] = new ShaderObj("sh_36", "vs_36", "ps_36", 1, 1, 0);
    m_aShaders.Add(m_apShaders[34]);
    m_apShaders[35] = new ShaderObj("sh_37", "vs_37", "ps_37", 1, 1, 0);
    m_aShaders.Add(m_apShaders[35]);
    m_apShaders[36] = new ShaderObj("sh_38", "vs_38", "ps_38", 1, 1, 0);
    m_aShaders.Add(m_apShaders[36]);
    m_apShaders[37] = new ShaderObj("sh_39", "vs_39", "ps_39", 1, 1, 0);
    m_aShaders.Add(m_apShaders[37]);
    m_apShaders[40] = new ShaderObj("sh_40", "vs_40", "ps_40", 0, 0, 0);
    m_aShaders.Add(m_apShaders[40]);
    m_apShaders[41] = new ShaderObj("sh_41", "vs_41", "ps_41", 0, 0, 0);
    m_aShaders.Add(m_apShaders[41]);
    m_apShaders[42] = new ShaderObj("sh_42", "vs_42", "ps_42", 0, 0, 0);
    m_aShaders.Add(m_apShaders[42]);
    m_apShaders[43] = new ShaderObj("sh_43", "vs_43", "ps_43", 0, 0, 0);
    m_aShaders.Add(m_apShaders[43]);
    m_apShaders[44] = new ShaderObj("sh_44", "vs_44", "ps_44", 0, 0, 0);
    m_aShaders.Add(m_apShaders[44]);
    m_apShaders[45] = new ShaderObj("sh_45", "vs_45", "ps_45", 0, 0, 0);
    m_aShaders.Add(m_apShaders[45]);
    m_apShaders[46] = new ShaderObj("sh_46", "vs_46", "ps_46", 0, 0, 1);
    m_aShaders.Add(m_apShaders[46]);
    m_apShaders[47] = new ShaderObj("sh_47", "vs_47", "ps_47", 0, 0, 1);
    m_aShaders.Add(m_apShaders[47]);
    m_apShaders[48] = new ShaderObj("sh_48", "vs_48", "ps_48", 0, 0, 1);
    m_aShaders.Add(m_apShaders[48]);
    m_apShaders[49] = new ShaderObj("sh_49", "vs_49", "ps_49", 0, 0, 1);
    m_aShaders.Add(m_apShaders[49]);
    m_apShaders[50] = new ShaderObj("sh_50", "vs_50", "ps_50", 0, 0, 1);
    m_aShaders.Add(m_apShaders[50]);
    m_apShaders[51] = new ShaderObj("sh_51", "vs_51", "ps_51", 0, 0, 1);
    m_aShaders.Add(m_apShaders[51]);
    m_apShaders[52] = new ShaderObj("sh_52", "vs_52", "ps_52", 0, 0, 1);
    m_aShaders.Add(m_apShaders[52]);
    m_apShaders[53] = new ShaderObj("sh_53", "vs_53", "ps_53", 0, 0, 1);
    m_aShaders.Add(m_apShaders[53]);
    m_apShaders[54] = new ShaderObj("sh_54", "vs_54", "ps_54", 0, 0, 1);
    m_aShaders.Add(m_apShaders[54]);
    m_apShaders[55] = new ShaderObj("sh_55", "vs_55", "ps_55", 0, 0, 1);
    m_aShaders.Add(m_apShaders[55]);
    m_apShaders[56] = new ShaderObj("sh_56", "vs_56", "ps_56", 1, 0, 1);
    m_aShaders.Add(m_apShaders[56]);
    m_apShaders[57] = new ShaderObj(0, "vs_57", "ps_57", 0, 0, 0);
    m_aShaders.Add(m_apShaders[57]);
    m_apShaders[58] = new ShaderObj("sh_58", "vs_58", "ps_58", 0, 0, 1);
    m_aShaders.Add(m_apShaders[58]);
    m_apShaders[59] = new ShaderObj("sh_59", "vs_59", "ps_59", 1, 0, 0);
    m_aShaders.Add(m_apShaders[59]);
    m_apShaders[60] = new ShaderObj("sh_60", "vs_60", "ps_60", 1, 0, 0);
    m_aShaders.Add(m_apShaders[60]);
    m_apShaders[61] = new ShaderObj("sh_61", "vs_61", "ps_61", 1, 0, 0);
    m_aShaders.Add(m_apShaders[61]);

    char szPath[128];
    ShaderObj** pList = m_aShaders.m_pData;
    for (int32_t i = 0; i < m_aShaders.m_nCount; ++i) {
        sprintf(szPath, "shaders\\%s", pList[i]->m_szFile);
        FILE* fp = fopen(szPath, "rb");
        if (fp == 0) {
            OutputDebugStringA("Failed to open shader: ");
            OutputDebugStringA(szPath);
            OutputDebugStringA("\n");
            continue;
        }
        fseek(fp, 0, 2);
        int32_t nSize = ftell(fp);
        fseek(fp, 0, 0);
        void* pBuf = malloc(nSize);
        if (pBuf == 0) {
            OutputDebugStringA("Failed to alloc shader: ");
            OutputDebugStringA(szPath);
            OutputDebugStringA("\n");
            fclose(fp);
            continue;
        }
        fread(pBuf, nSize, 1, fp);
        fclose(fp);
        pList[i]->Compile(pBuf, nSize);
        free(pBuf);
    }
    m_bInitialized = 1;
}
