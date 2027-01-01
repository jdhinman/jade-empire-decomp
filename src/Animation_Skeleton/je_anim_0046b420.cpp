// Function: je_anim_0046b420
// Address:  0x0046b420 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:43.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b420
/*
 * Notes:
 * Animation table accessor at 0x0046B420, thiscall, one unsigned index, ret 4. The owner holds a table pointer at +0x0c. The table stores 188-byte records at +0x4c and the record count at +0x50. On a valid index the function returns the address of byte +0x0c inside that record, not the record base. If the index is out of range on the first unsigned compare, or if the computed record pointer is null, it returns table+0x7c instead of null. A second count compare exists after the record pointer is formed; its fail path zeros the pointer and returns 0+0x0c, the same dead null-field pattern as 0x0046B3E0/0x0046B470. The only caller is 0x00580B50. Modders expanding the style-anim table must keep the 188-byte stride, the +0x4c/+0x50 table layout, and the two returned interior addresses +0x0c and +0x7c. Because the miss path returns table+0x7c rather than 0, callers cannot treat a non-null result as proof that the index was valid.
 */

struct Rec188 {
    char m_pad[0xc];
    char m_field0c;
    char m_rest[188 - 0xd];
};

struct Table {
    char m_pad[0x4c];
    Rec188* data;
    unsigned int count;
    char m_pad54[0x7c - 0x54];
    char m_field7c;
};

struct Outer {
    char m_pad[0xc];
    Table* tbl;
    void* Get(unsigned int i);
};

void* Outer::Get(unsigned int i)
{
    volatile Table* t = this->tbl;
    Rec188* p = (i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0;
    return p ? (void*)&((i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0)->m_field0c
             : (void*)&t->m_field7c;
}
