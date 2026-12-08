// Function: je_anim_004fd800
// Address:  0x004fd800 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T20:01:58.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd800
/*
 * Notes:
 * 44-byte pointer setter in Animation_Skeleton.cpp (VA 0x004fd800), __thiscall: this in ECX, one pointer argument at [esp+0x8] after push esi, callee cleans the argument (ret 0x4). this+0x1c is the managed pointer field. Behavior: old = m_p; m_p = p; if (old != 0 && p == 0) { if (Check() == 0) Notify(0); }. Both helpers are member functions of the same class invoked on this (ECX reloaded from ESI before each call), so this is a release/teardown path that runs only when the last non-null owner is being cleared and the object reports not-ready. Check returns an int/pointer in EAX; Notify takes one int argument pushed on the stack. There are no locals and no frame beyond push esi, so /GS emits no cookie. Invariants: the field always holds the new value even when the teardown runs; the teardown never runs on a null-to-non-null or non-null-to-non-null transition. Edge cases: p == old is allowed and still stores (no self-check); a null old pointer short-circuits before any call; Check() is called at most once and Notify only when it fails.
 */

struct T;

struct C {
    char pad[0x1c];
    T* m_p;
    int  Check();
    void Notify(int n);
    void Set(T* p);
};

void C::Set(T* p) {
    T* old = m_p;
    m_p = p;
    if (old && !p) {
        if (!Check())
            Notify(0);
    }
}
