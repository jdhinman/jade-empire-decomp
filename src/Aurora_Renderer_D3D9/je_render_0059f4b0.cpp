// Function: je_render_0059f4b0
// Address:  0x0059f4b0 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:50:19.611Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f4b0
/*
 * Notes:
 * Aurora renderer helper. The owning object carries a virtual table and caches a small record at this+0x70; the record's float field is at +0x18. Commit(int a, int b, float f) is the value setter: with no record cached it first asks the object's own virtual Accept(a, b) for permission and returns silently when the predicate refuses; with a record already present no predicate call is made. Both paths store f only when f*f <= 0.0f - since a square is never negative this means exactly zero, and the source uses a less-or-equal comparison against zero, which is why the codegen is the x87 and-test form (fcomp + test ah,0x41 + jp) rather than the equality form. The float is copied with mov, so the field is a plain float written as raw bits. The virtual call is a real vtable dispatch, not a cached function pointer: the target loads only the vtable base (mov eax,[esi]) and calls the slot directly (call [eax+0x24]).
 */

struct JE_RenderSlot
{
    char m_pad[0x18];
    float m_value;
};

struct JE_RenderOwner
{
    char m_pad[0x6c];
    JE_RenderSlot* m_slot;

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual bool Accept(int a, int b);

    void Commit(int a, int b, float f);
};

void JE_RenderOwner::Commit(int a, int b, float f)
{
    if (m_slot == 0)
    {
        if (!Accept(a, b))
            return;
        if (f * f <= 0.0f)
            m_slot->m_value = f;
    }
    else
    {
        if (f * f <= 0.0f)
            m_slot->m_value = f;
    }
}
