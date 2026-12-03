// Function: je_render_005bd9a0
// Address:  0x005bd9a0 (513 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:27.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bd9a0
/*
 * Notes:
 * Purpose: CAuroraNode::sub_005bd9a0 (Aurora_Renderer_D3D9.cpp) parses a single ASCII resource/node line for an Aurora renderer node subclass and then delegates to its base-class line parser (ParseLineBase). When the global byte flag g_bSkipAsciiParse is zero, it extracts the leading keyword token via je_render_005b6600(line) and compares it case-insensitively (_stricmp / je_crt_006b56cc) against 10 distinct keywords in independent sequential if-statements (not else-if). Struct layout & offsets: +0x3c float m_fParam3C (parsed at line+9 via sscanf, clamped to >= 0.01f / 0x3c23d70a), +0x40 float m_fParam40 (line+7), +0x44 float m_fParam44 (line+9), +0x48 float m_fParam48 (line+12), +0x4c 4-byte aligned field m_fParam4C (line+18, 4-byte spacing to +0x54; must not be 8-byte aligned double or MSVC pads to +0x50), +0x54 4-byte aligned field m_fParam54 (line+20), +0x5c int m_nParam5C (parsed via je_render_005b6760 at line+18), +0x60 Vector3 m_vParam60 (line+15), +0x6c Vector3 m_vParam6C (line+16), and +0x78 int m_nParam78 (parsed via je_render_005b6760 at line+19). ABI & MSVC 2003 codegen rationale: __thiscall member function taking one const char* stack parameter (ret 0x4). Right-to-left evaluation of _stricmp(key, je_render_005b6600(line)) allows MSVC /O2 to defer stack cleanup after the __cdecl token call and merge both into a single add esp, 0xc. Passing &m_vParam60 and &m_vParam6C to an inline ParseVec3(const char*, Vector3*) helper induces lea eax, [edi+0x60]/[edi+0x6c] followed by [eax+0x8] and [eax+0x4] addressing rather than direct edi-relative offsets. The < 0.01f clamp emits x87 fld/fcomp/fnstsw ax/test ah, 0x5/jp, storing 0x3c23d70a (0.01f). Edge cases: when g_bSkipAsciiParse is non-zero, all 10 parses and the 0.01f clamp are skipped, but ParseLineBase(line) still runs; NaN in m_fParam3C sets C2+C0 (even parity in ah & 0x5) so jp skips clamping; line+N offsets assume exact keyword-plus-delimiter prefix lengths.
 */

#include "je_common.h"

extern bool g_bSkipAsciiParse;

extern "C" {
    const char* __cdecl je_render_005b6600(const char* line);
    int __cdecl _stricmp(const char* a, const char* b);
    int __cdecl sscanf(const char* str, const char* fmt, ...);
    void __cdecl je_render_005b6760(const char* str, int* outVal);
}

static inline void ParseVec3(const char* str, Vector3* out) {
    sscanf(str, "%f %f %f", &out->x, &out->y, &out->z);
}

class CAuroraNodeBase {
public:
    void ParseLineBase(const char* line);
};

class CAuroraNode : public CAuroraNodeBase {
public:
    uint8_t m_pad00[0x3c];
    float m_fParam3C;
    float m_fParam40;
    float m_fParam44;
    float m_fParam48;
    float m_fParam4C;
    float m_fPad50;
    float m_fParam54;
    float m_fPad58;
    int m_nParam5C;
    Vector3 m_vParam60;
    Vector3 m_vParam6C;
    int m_nParam78;

    void sub_005bd9a0(const char* line);
};

void CAuroraNode::sub_005bd9a0(const char* line) {
    if (!g_bSkipAsciiParse) {
        if (_stricmp("key_01", je_render_005b6600(line)) == 0) {
            sscanf(line + 9, "%f", &m_fParam3C);
        }
        if (_stricmp("key_02", je_render_005b6600(line)) == 0) {
            sscanf(line + 7, "%f", &m_fParam40);
        }
        if (_stricmp("key_03", je_render_005b6600(line)) == 0) {
            sscanf(line + 9, "%f", &m_fParam44);
        }
        if (_stricmp("key_04", je_render_005b6600(line)) == 0) {
            sscanf(line + 12, "%f", &m_fParam48);
        }
        if (_stricmp("key_05", je_render_005b6600(line)) == 0) {
            sscanf(line + 18, "%f", &m_fParam4C);
        }
        if (_stricmp("key_06", je_render_005b6600(line)) == 0) {
            sscanf(line + 20, "%f", &m_fParam54);
        }
        if (_stricmp("key_07", je_render_005b6600(line)) == 0) {
            je_render_005b6760(line + 18, &m_nParam5C);
        }
        if (_stricmp("key_08", je_render_005b6600(line)) == 0) {
            ParseVec3(line + 15, &m_vParam60);
        }
        if (_stricmp("key_09", je_render_005b6600(line)) == 0) {
            ParseVec3(line + 16, &m_vParam6C);
        }
        if (_stricmp("key_10", je_render_005b6600(line)) == 0) {
            je_render_005b6760(line + 19, &m_nParam78);
        }
        if (m_fParam3C < 0.01f) {
            m_fParam3C = 0.01f;
        }
    }
    ParseLineBase(line);
}
