// Function: je_render_005f4210
// Address:  0x005f4210 (1091 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:14:36.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4210
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall serialization/debug-dump method (VA 0x005F4210, 1091 bytes, ret 0x4, called by je_render_005f4b20). Formats thirteen properties of a D3D9 renderer material/state descriptor into a 64-byte stack scratch buffer via je_render_005d5030 (a __cdecl snprintf-style formatter taking dst, 0x40, fmt, ...) and appends each formatted piece onto the caller-supplied output string (char* outBuf at [esp+0x58]) using MSVC /Oi intrinsic strcat. Struct offsets read from this (EBX): +0x00, +0x04, +0x08 (32-bit integer fields); +0x0C, +0x10, +0x14, +0x18, +0x1C (five scalar floats promoted to 64-bit doubles on the x87 stack for varargs); +0x20 and +0x21 (two single-byte boolean/flag fields zero-extended via movzx); +0x24..+0x2C and +0x30..+0x38 (two Vector3 triplets formatted as three doubles each); and +0x54/+0x58 (two 32-bit blend-state fields mapped into a compact mode integer: 1 when (+0x54==0 && +0x58==2), 2 when (+0x54==2 && +0x58==3), else 0). ABI/codegen notes: the 64-byte local char array triggers VC7.1 /GS stack-cookie protection (0x44-byte frame, cookie at [esp+0x50], checked via je_crt_006b2a40), outBuf is hoisted into EBP on first strcat and decremented in place on the final strcat, and MSVC optimizes mode=2 to mov ecx, eax since EAX already holds 2. Edge cases: outBuf must be a valid NUL-terminated buffer with sufficient capacity for all 13 concatenated chunks (no total-length bounds check is performed on outBuf, only the 64-byte per-chunk limit on the temporary buffer), and unrecognized (+0x54, +0x58) pairs default to blendMode 0.
 */

#include "je_common.h"
#include <string.h>

extern "C" int __cdecl AuroraFormatString(char* dst, uint32_t size, const char* fmt, ...);

struct D3D9MaterialState {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    float m_fField0C;
    float m_fField10;
    float m_fField14;
    float m_fField18;
    float m_fField1C;
    uint8_t m_bFlag20;
    uint8_t m_bFlag21;
    uint8_t m_pad22[2];
    Vector3 m_vVec24;
    Vector3 m_vVec30;
    uint32_t m_pad3C[6];
    int32_t m_nBlendSrc;
    int32_t m_nBlendDst;

    void sub_005f4210(char* outBuf);
};

void D3D9MaterialState::sub_005f4210(char* outBuf) {
    char buf[64];

    AuroraFormatString(buf, 64, "%d", m_nField00);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f", m_fField0C);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%d", m_nField04);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%d", m_nField08);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f", m_fField10);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f", m_fField14);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f", m_fField18);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f", m_fField1C);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f %f %f", m_vVec24.x, m_vVec24.y, m_vVec24.z);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%f %f %f", m_vVec30.x, m_vVec30.y, m_vVec30.z);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%d", m_bFlag20);
    strcat(outBuf, buf);

    AuroraFormatString(buf, 64, "%d", m_bFlag21);
    strcat(outBuf, buf);

    int32_t blendMode = 0;
    if (m_nBlendSrc == 0 && m_nBlendDst == 2) {
        blendMode = 1;
    } else if (m_nBlendSrc == 2 && m_nBlendDst == 3) {
        blendMode = 2;
    }
    AuroraFormatString(buf, 64, "%d", blendMode);
    strcat(outBuf, buf);
}
