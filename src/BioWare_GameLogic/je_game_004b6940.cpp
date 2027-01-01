// Function: je_game_004b6940
// Address:  0x004b6940 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:47.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6940
/*
 * Notes:
 * CResHolder constructor at 0x004B6940. this arrives in ECX. The body calls the initializer at 0x00654D20 with the same this pointer, then returns the object in EAX so callers can chain allocation and construction. No stack arguments and a plain ret. The saved ESI is required because the initializer may clobber ECX, and the constructor ABI must still produce the original this pointer. Modders replacing this routine must preserve the EAX return of the incoming object; dropping it would break every caller that uses the constructed pointer immediately. The initializer is the only side effect visible here: whatever fields 0x00654D20 writes become the constructed state of the holder.
 */

struct CResHolder {
    void Init();
    CResHolder();
};
CResHolder::CResHolder() {
    Init();
}
