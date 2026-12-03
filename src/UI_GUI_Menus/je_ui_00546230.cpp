// Function: je_ui_00546230
// Address:  0x00546230 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:29:24.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546230
/*
 * Notes:
 * UI mode-guarded reset handler in UI_GUI_Menus (sub_00546230, 94B, frameless __thiscall with 2 stack args, ret 8). When requested mode equals 1 or equals the address-identity sentinel (int)&g_mode (linked at 0x75B528 in GOG binary, a .data slot holding 0), it invalidates two cached panel slots (m_a/m_b at +0x6760/+0x6768 set to -1), invokes engine object at g_eng->s with constants 7 and (0x5b,0) in fixed order, sets state field m_c at +0x6778 to 6, then calls Bar() refresh. First stack arg u is explicitly unused. Invariants for modders: m_a/m_b always paired (-1 together), m_c becomes 6 only on taken branch, engine call order 7-then-(0x5b,0) is load-bearing for panel init, and the 1-vs-sentinel OR preserves a forced-reset path (mode 1) even when sentinel address changes across builds. Compiler quirks: MSVC 2003 /O2 /Oy /GR- frameless, this in ECX, push esi preserved, OFFSET compare emits cmp eax imm32 (3D) versus memory cmp (3B), /GS not needed here, no EBP frame, no CRT dependency in TU.
 */

struct Sub { void M(int v); void M(int a, int b); };
struct Eng { char _p[0xB4]; Sub* s; };
extern int g_mode;
extern Eng* g_eng;
class Mgr {
public:
void Foo(int u, int mode);
void Bar();
char _pad0[0x6760];
int m_a;
char _pad1[4];
int m_b;
char _pad2[12];
int m_c;
};
void Mgr::Foo(int u, int mode) {
(void)u;
if (mode == 1 || mode == (int)&g_mode) {
m_a = -1;
m_b = -1;
g_eng->s->M(7);
g_eng->s->M(0x5b, 0);
m_c = 6;
Bar();
}
}
