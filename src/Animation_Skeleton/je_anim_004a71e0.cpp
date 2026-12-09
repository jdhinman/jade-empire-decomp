// Function: je_anim_004a71e0
// Address:  0x004a71e0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:17:42.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a71e0
/*
 * Notes:
 * Intrusive reference-count release for a shared engine object (thiscall member, no stack arguments, only ESI saved). Object layout used here: +0x4 is a 16-bit reference counter and +0x8 is a 32-bit flag word whose top two bits encode an allocation class; the value 0x40000000 marks an object that lives in the shared/global pool. When the counter is greater than 1 and the class bits say shared, the function loads a global holder pointer (ds-relative global), reads the pointer at holder+0x4c, dereferences it once more to get an inner object, and dispatches virtual slot 3 (vtable offset 0xc) on it. That call is a per-object notification or bookkeeping hook, not a destructor, since the object survives. After the hook the 16-bit counter is post-decremented and the pre-decrement value is zero-extended into EAX as the return value. When the counter is 1 or less the function tail-jumps to Free() with this still in ECX and no return instruction of its own, the usual last-reference path that hands ownership to the deallocator. Compiler note: the post-decrement expression is what keeps the counter in CX; splitting it into a temporary plus a store makes MSVC 2003 materialize the value in AX and fold the subtraction into lea.
 */

struct Inner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct Holder
{
    char    m_pad[0x4c];
    Inner** m_inner;
};

struct Global
{
    Holder* GetHolder(void* o);
};

extern Global* g_global;

struct Outer
{
    char m_unused[4];
    unsigned short m_refs;   // +0x4
    unsigned short m_pad;
    unsigned int   m_flags;  // +0x8
    int Release();
    int Free();
};

int Outer::Release()
{
    if (m_refs > 1)
    {
        if ((m_flags & 0xc0000000u) == 0x40000000u)
        {
            Holder* h = g_global->GetHolder(this);
            Inner* in = *h->m_inner;
            in->v3();
        }
        return m_refs--;
    }
    return Free();
}
