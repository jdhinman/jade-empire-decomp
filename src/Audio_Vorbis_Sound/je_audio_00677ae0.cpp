// Function: je_audio_00677ae0
// Address:  0x00677ae0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:40:02.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677ae0
/*
 * Notes:
 * Jade Empire Audio_Vorbis_Sound helper at 0x677ae0 (35B). Manages a fixed table of 5 vorbis voices, each 20 bytes: base int* buffer, active index, use counter plus padding. Takes unsigned slot id, returns early when id>=5 (jae guard prevents OOB), then increments base[idx] (sample or loop counter) and the per-voice cnt. Called from AI/game/CRT paths, so this is the shared voice-touch routine run when a sound slot is reused. For modders: hooking here logs every voice bump, raising the 5-slot limit needs Entry layout plus all callers, and the trailing lea (address recompute into ECX) is MSVC2003 idiom for post-increment address retention. Changing base/idx semantics alters mixing without touching decoders.
 */

struct Entry77AE0 { int* base; int idx; int cnt; int pad0; int pad1; };
class C77AE0 { public: Entry77AE0 arr[5]; void M(unsigned int i); };
void C77AE0::M(unsigned int i) {
    if (i >= 5) return;
    Entry77AE0* e = &arr[i];
    e->base[e->idx]++;
    e->cnt++;
}
