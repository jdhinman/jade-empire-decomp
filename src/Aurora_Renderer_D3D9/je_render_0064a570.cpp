// Function: je_render_0064a570
// Address:  0x0064a570 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:33:26.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a570
/*
 * Notes:
 * Sibling of the dword accessor in the same TU, but this one reads a signed 16-bit field and widens it to a full int. The movsx proves the source type is a signed short, so negative values survive; a zero-extending version elsewhere would indicate unsigned. The table at +0x24 is shared by the whole family of accessors, which means all of them index the same slot array and only the field offset and width differ.
 */

struct T { char pad[0x10]; short s; };
struct S { char pad[0x24]; T** items; int Get(int i); };
int S::Get(int i) { return items[i]->s; }
