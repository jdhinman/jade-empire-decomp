// Function: je_game_0047a300
// Address:  0x0047a300 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:24.933Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a300
/*
 * Notes:
 * This method copies a 12-byte string argument into the embedded string member at this+0x1418. The argument is passed by value, so the caller constructs a temporary and this function owns its destruction. After the SEH frame is installed, the body takes the address of the stack argument, adjusts this to the +0x1418 member, and calls the string copy-assignment helper. EH state then drops to -1 and the by-value argument destructor runs before the fs:0 chain is restored. The ABI is thiscall with three stack dwords (the 12-byte string), cleaned by ret 0xc. The heuristic stdcall hint is only the ret 0xc; ECX is live and is adjusted by add ecx,0x1418. Modders changing the panel layout must keep the +0x1418 string member, which is the same offset used by sibling GUI title/confirm-script fields. Passing the string by value is required: a const-reference parameter would not emit the argument destructor.
 */

struct Str {
    int a,b,c;
    void Assign(const Str* other);
    ~Str();
};
struct Obj {
    char pad[0x1418];
    Str m;
    void Set(Str s);
};
void Obj::Set(Str s) {
    m.Assign(&s);
}
