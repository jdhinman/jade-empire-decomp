// Function: je_anim_0046b470
// Address:  0x0046b470 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:07:24.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b470
/*
 * Notes:
 * Behavioral notes for modders: this is a __thiscall member with one stack argument (ret 0x4), effectively 'int Get(int index)'. It reads a table object from this+0xc, then returns table->data[index].f44 when index < table->count and the computed element address is non-null, otherwise 0. The element stride is 188 bytes (0xBC), the field read is at +0x44. The second bounds check re-reads count and its false path dereferences a null pointer at +0x44 (xor esi,esi; mov eax,[esi+0x44]) - that path is unreachable in practice because there are no calls between the two checks, so count cannot change, but the target binary contains it and a matching candidate must reproduce it. The only caller is sub_4A0A70, which passes the object at *(dword_76C924 + 0xAC) and a saved index and treats a zero return as 'entry missing'. The same accessor template is instantiated in neighbouring functions at 0x46b3a0 (+4), 0x46b3e0 (+8) and 0x46b420 (returns &element+0xc / +0x7c), which is useful when a sibling needs the same treatment.
 */

struct Rec188 { char pad0[0x44]; int f44; char rest[188 - 0x48]; };
struct Table { char pad[0x4c]; Rec188* data; unsigned int count; };
struct Outer { char pad[0xc]; Table* tbl; int Get(int i); };

int Outer::Get(int i)
{
    volatile Table* t = this->tbl;
    Rec188* p = (i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0;
    return p ? ((i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0)->f44 : 0;
}
