// Function: je_ui_00546230
// Address:  0x00546230 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T14:29:24.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546230
/*
 * Notes:
 * UI manager mode gate in UI_GUI_Menus.cpp (94B, __thiscall, 2 stack args, second selects behavior). Purpose: accepts only mode==1 or mode==address-of g_mode sentinel, otherwise returns silently; on accept writes -1 to status words at +0x6760/+0x6768, pokes the engine subsystem at g_eng+0xB4 with codes 7 then (0x5b,0), stamps +0x6778=6 and runs member Bar() (je_ui_00545c10) to refresh. The (int)&g_mode compare is a classic identity/sentinel dispatch: callers pass either literal 1 or the address of the shared config word, never its value — do not confuse with *g_mode. Inputs: ECX=this (~26KB manager), u unused, mode selector. Output: none (ret 8). Invariants: g_eng and g_eng->s valid, this+0x6760..+0x6778 writable. Edge: any other mode value is a silent no-op (no error). Modding: to force the refresh path, call with 1; to reroute engine pokes, hook g_eng->s methods; +0x6778==6 marks the applied state, +0x6760/+0x6768==-1 marks the selected slot.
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
