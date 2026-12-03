// Function: je_crt_00429ba0
// Address:  0x00429ba0 (570 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:31.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429ba0
/*
 * Notes:
 * Function sub_00429ba0 (je_crt_00429ba0, Engine_Runtime_CRT.cpp) creates and registers a 0xc4-byte runtime entry (e.g., an audio/emitter or game-object tracking record) after configuring slot 0x41 on the subsystem at g_pApp+0xb4. First, it queries an identifier from g_pApp->suba0 (offset 0xa0) via je_crt_004260f0, resets slot 0x41 on g_pApp->subb4 (offset 0xb4) via je_crt_005653b0(0x41, 0), and configures the slot entry returned by je_crt_0055d9f0(0x41): setting limit 0x5f5e0ff (99999999), clearing two flags/modes to 0, capturing fields at entry+0x1098 and entry+0x109c, setting range (-1, 1), binding the saved identifier with flag 0, and clearing the flag again. It then allocates a 0xc4-byte SaveEntry via operator new (je_crt_006b27aa) and invokes its non-throwing constructor (je_game_00408f30, declared throw() so MSVC 2003 /EHsc omits an extra SEH state around new). Key SaveEntry offsets populated: +0x04 (entry+0x1098), +0x60 (entry+0x109c), +0x64 (arg0), +0x68 (g_pApp+0xd44c via inline getter GetD44C()), +0x6c (-1, reusing edi loaded via or edi,-1 which also restores the SEH state at epilogue), +0x70 (0), +0x71 (arg1 byte), +0x72 (64-byte char buffer filled via __cdecl copy(dst, 0x40, src)), +0xb4/+0xb8/+0xbc (Vector3 x/y/z copied component-wise to avoid lea-based aggregate assignment), and +0xc0 (1). A 12-byte local string object (at esp+0xc, SEH state 0) is formatted via variadic __cdecl Format (je_game_00653fc0), resolved via g_pApp->GetSub0C()->ResolveName(str, 0xffff, 0) (je_res_0065b4c0, returning a 12-byte temporary at esp+0x18 under SEH state 1, assigned via operator= je_crt_00653700 and destroyed via je_render_005a1a50), copied into entry+0x72 using CStr() (je_crt_00653f10), and the entry is registered via g_pApp->AddEntry(entry, 0). ABI & codegen notes: __thiscall member function with 5 stack dwords (ret 0x14) and 0x18-byte local frame for two 12-byte strings; inline accessors GetD44C() and GetSub0C() on AppGlobal are crucial because they produce exact MSVC 2003 live-range boundaries that keep arg1 in al (preventing premature cl hoisting before +0x68) and schedule mov ecx,[edx+0xc] before argument pushes to ResolveName. Edge case: if operator new returns null, the constructor is skipped and esi becomes 0, followed by direct field writes without a null guard (matching original binary behavior).
 */

#include "je_common.h"

struct SubA0 { uint32_t GetId(); };
struct Entry41 {
    uint8_t pad0[0x1098];
    uint32_t field_1098;
    uint32_t field_109c;
    void SetLimit(int32_t val);
    void SetFlag(int32_t val);
    void SetMode(int32_t val);
    void SetRange(int32_t a, int32_t b);
    void BindId(uint32_t id, int32_t flag);
};
struct SubB4 {
    void ResetSlot(int32_t slot, int32_t val);
    Entry41* GetEntry(int32_t slot);
};
struct LocalStr {
    char* data;
    uint32_t len;
    uint32_t cap;
    LocalStr();
    ~LocalStr();
    LocalStr& operator=(const LocalStr& rhs);
    const char* CStr();
    void __cdecl Format(const char* fmt, ...);
};
struct Sub0C {
    LocalStr ResolveName(const LocalStr& src, uint32_t flags, int32_t extra);
};
struct SaveEntry {
    uint32_t field_00;
    uint32_t field_04;
    uint8_t pad08[0x58];
    uint32_t field_60;
    uint32_t field_64;
    uint32_t field_68;
    int32_t field_6c;
    uint8_t field_70;
    uint8_t field_71;
    char name[0x40];
    Vector3 pos;
    uint8_t field_c0;
    SaveEntry() throw();
};
struct AppGlobal {
    uint8_t pad0[0x0c];
    Sub0C* sub0c;
    uint8_t pad10[0x90];
    SubA0* suba0;
    uint8_t padA4[0x10];
    SubB4* subb4;
    uint8_t padB8[0xd394];
    uint32_t field_d44c;
    void AddEntry(SaveEntry* entry, int32_t flag);
    Sub0C* GetSub0C() { return sub0c; }
    uint32_t GetD44C() { return field_d44c; }
};
extern AppGlobal* g_pApp;
extern "C" void __cdecl SafeCopyStr(char* dst, uint32_t maxLen, const char* src);

struct TargetClass {
    void sub_00429ba0(uint32_t arg0, uint8_t arg1, Vector3 pos);
};

void TargetClass::sub_00429ba0(uint32_t arg0, uint8_t arg1, Vector3 pos) {
    uint32_t savedId = g_pApp->suba0->GetId();
    g_pApp->subb4->ResetSlot(0x41, 0);
    g_pApp->subb4->GetEntry(0x41)->SetLimit(0x5f5e0ff);
    g_pApp->subb4->GetEntry(0x41)->SetFlag(0);
    g_pApp->subb4->GetEntry(0x41)->SetMode(0);
    uint32_t val1098 = g_pApp->subb4->GetEntry(0x41)->field_1098;
    g_pApp->subb4->GetEntry(0x41)->SetRange(-1, 1);
    uint32_t val109c = g_pApp->subb4->GetEntry(0x41)->field_109c;
    g_pApp->subb4->GetEntry(0x41)->BindId(savedId, 0);
    g_pApp->subb4->GetEntry(0x41)->SetFlag(0);

    SaveEntry* entry = new SaveEntry();
    entry->field_64 = arg0;
    entry->field_04 = val1098;
    entry->field_60 = val109c;
    entry->field_68 = g_pApp->GetD44C();
    entry->field_6c = -1;
    entry->field_70 = 0;
    entry->field_71 = arg1;
    entry->field_c0 = 1;

    LocalStr str;
    str.Format("%s", "fmt");
    str = g_pApp->GetSub0C()->ResolveName(str, 0xffff, 0);
    SafeCopyStr(entry->name, 0x40, str.CStr());
    entry->pos.x = pos.x;
    entry->pos.y = pos.y;
    entry->pos.z = pos.z;
    g_pApp->AddEntry(entry, 0);
}
