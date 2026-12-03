// Function: je_ui_0046cda0
// Address:  0x0046cda0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:34:10.092Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046cda0
/*
 * Notes:
 * UI menu object vector deleting destructor in UI_GUI_Menus.cpp (95 bytes, frameless, __thiscall returning void*). Manages lifetime for an 88-byte (0x58) UI element such as menu/inventory items. Flags byte: bit 1 chooses array teardown using element count stored at this-4 with base this-4, bit 0 requests heap free after destruction. Array path invokes a 4-arg __stdcall vector helper with size 0x58 and a destructor function immediate, then conditionally frees base via __cdecl free and returns base. Scalar path installs the class vtable via OFFSET immediate, runs member Init with -1 (0xFF), conditionally frees this and returns this. Register allocation is load-bearing: flags survive calls in ebx (mov bl plus dual test bl idiom), this survives in esi, base survives in edi across the free call. Edge cases: count zero skips element loop in helper, free bit clear leaks intentionally for embedded instances, vector path never touches vtables per element. Compiler quirks: MSVC .NET 2003 vector deleting dtor shape with dual ret 4, __stdcall callee cleanup for the array helper versus __cdecl caller cleanup for free, OFFSET immediates for vtable and destructor pointer, and /Oy frameless reuse with no EBP frame. Modders duplicating menu items must preserve the this-4 count header and 0x58 stride, and keep Init(-1) semantics for fresh scalar instances.
 */

extern int g_cookie;
extern int g_vt;
void Cleanup(void* p);
void __stdcall ExtSetup(void* a, int b, int c, void* d);
class In {
public:
int m_tag;
void M(int x);
void* Foo(unsigned char f);
};
void* In::Foo(unsigned char f) {
unsigned char b = f;
if (b & 2) {
int old = *(int*)((char*)this - 4);
char* base = (char*)this - 4;
ExtSetup(this, 0x58, old, (void*)&g_cookie);
if (b & 1) Cleanup(base);
return base;
}
else {
m_tag = (int)&g_vt;
M(0xff);
if (b & 1) Cleanup(this);
return this;
}
}
