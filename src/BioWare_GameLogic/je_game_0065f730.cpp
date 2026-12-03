// Function: je_game_0065f730
// Address:  0x0065f730 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:46:43.380Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f730
/*
 * Notes:
 * Teardown helper for a BioWare game-logic holder that owns a reference-counted Member resource in Jade Empire. Stores a marker pointer at offset 0 unconditionally, then when the Member slot at offset 8 is non-null optionally runs its non-virtual Pre cleanup when the flag at offset 4 is set and clears the flag. Asks the global manager to unregister the Member and when that returns zero safely deletes the Member through its virtual destructor with delete flags 1 and nulls the slot to avoid double free. Null Member skips all cleanup. Low bit of the incoming flags selects operator delete of the holder itself, then returns the holder pointer for chaining, which is the classic scalar-deleting-destructor tail. Used when game objects release shared script or resource handles during level teardown. Frameless __thiscall with one stack flag keeps the path cheap. Edge cases: null slot skips, zero flag skips Pre, nonzero unregister result skips virtual delete, flags bit controls self-delete, slot nulling prevents use-after-free.
 */

struct Member {
    void Pre();
    virtual ~Member();
};
struct Mgr {
    int Unreg(Member* m);
};
extern Mgr* g_pMgr;
extern int g_marker;
struct Holder {
    void* p0;
    int f4;
    Member* p8;
    Holder* Close(int flags);
};
Holder* Holder::Close(int flags) {
    Member* m = p8;
    p0 = &g_marker;
    if (m) {
        if (f4) {
            p8->Pre();
            f4 = 0;
        }
        if (g_pMgr->Unreg(p8) == 0) {
            if (p8) {
                delete p8;
            }
            p8 = 0;
        }
    }
    if (flags & 1) {
        delete (char*)this;
    }
    return this;
}
