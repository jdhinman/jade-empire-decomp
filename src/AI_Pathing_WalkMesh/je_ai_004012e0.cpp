// Function: je_ai_004012e0
// Address:  0x004012e0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:24:42.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004012e0
/*
 * Notes:
 * Tiny initializer for an 8-byte tagged value: two int fields, m_tag at +0x0 and m_value at +0x4. The member takes one int argument, writes m_tag = 1, m_value = argument, and returns the object pointer. The function is __thiscall: this in ECX, the argument on the stack, callee-cleaned (ret 0x4). Codegen detail: because the function returns this, the compiler materializes EAX = ECX before the stores and keeps both field writes based on EAX; the argument is then loaded into the now-free ECX and written straight to [eax+4]. This is the canonical MSVC 2003 shape for a fluent setter/initializer returning its own object, and it is why a plain void setter (20% match) is wrong. Callers use it to stamp a tagged entry with a payload id.
 */

struct TaggedValue { int m_tag; int m_value; TaggedValue* Init(int v); };
TaggedValue* TaggedValue::Init(int v) { m_tag = 1; m_value = v; return this; }
