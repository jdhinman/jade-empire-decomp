// Function: je_render_0040eda0
// Address:  0x0040eda0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:44.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040eda0
/*
 * Notes:
 * Material-mask lookup used by walkmesh and hit testing. The function takes one integer material id and returns a bitmask. Ids 0 through 5 map to masks 1, 7, 4, 3, 6, and 5. Id 6 is a valid table index but returns 0 without asserting. Any id above 6 takes the default path: load the global app object, read the logger pointer at +8, call Fail with line 0xa5 and two string addresses, then return 0. ABI is cdecl with one stack argument and plain ret. The compare against 6 exists because case 6 is a real switch arm; collapsing it into default shrinks the compare to 5 and breaks the match. Modders adding a mask for id 6 should replace the return 0 arm. The earlier 151-byte boundary issue is already split; this 83-byte packet is only the switch.
 */

struct Log { void Fail(int line, const char* a, const char* b); };
struct App { char pad[8]; Log* log; };
extern App* g_app;
extern const char kFile[];
extern const char kMsg[];
int __cdecl MaterialMask(int id) {
    switch (id) {
    case 0: return 1;
    case 1: return 7;
    case 2: return 4;
    case 3: return 3;
    case 4: return 6;
    case 5: return 5;
    case 6: return 0;
    default:
        g_app->log->Fail(0xa5, kFile, kMsg);
        return 0;
    }
}
