// Function: je_audio_00676960
// Address:  0x00676960 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:48:23.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676960
/*
 * Notes:
 * VorbisVoice::Update refreshes the per-voice SampleRef (12-byte POD: data pointer, frame count, gain) from a by-value argument. It first bails unless the global AudioSettings object at +0x260 is enabled. The 12-byte struct assignment sample = s is what makes MSVC 7.1 materialize the destination address (this+0x14) in edx/eax instead of folding the stores into memory operands, and it forces the early push esi since esi is the only free callee-saved register for streaming the three values from the incoming stack slots. The gain field is then read, incremented by 0.5f and stored back (the same x87 value is kept in the [esp+0x8] spill for both fst and the later integer reinterpretation passed to the callee). After that it walks chain (this+0x20) -> next (+0x8) -> index (+0xc); a nonzero index other than -1 triggers a message to the audio helper je_audio_006747e0(index, 6, data, frames, bitcast(gain), 0) - a six-argument __cdecl call cleaned up with add esp,0x18. This is the per-frame voice parameter push used by the Vorbis sound mixer; callers include the audio update loop and the game-side sound manager.
 */

struct SampleRef {
    void* data;
    int   frames;
    float gain;
};

struct CBaseNode {
    char      pad[8];
    CBaseNode* next;
    int        index;
};

struct AudioSettings {
    char pad0[0x260];
    int  enabled;
};

static AudioSettings  g_settings_obj;
static AudioSettings* g_settings = &g_settings_obj;

struct VorbisVoice {
    char     pad0[8];
    int      active;
    char     pad1[8];
    SampleRef sample;
    CBaseNode* chain;
    void  Update(SampleRef s);
};

extern void je_audio_006747e0(int, int, int, int, int, int);

void VorbisVoice::Update(SampleRef s) {
    if (g_settings->enabled == 0) return;

    sample = s;

    float gain = sample.gain + 0.5f;
    sample.gain = gain;

    if (active == 0) return;

    CBaseNode* n = chain;
    if (n == 0) return;
    CBaseNode* m = n->next;
    if (m == 0) return;
    int val = m->index;
    if (val == -1) return;

    je_audio_006747e0(val, 6, (int)sample.data, sample.frames, *(int*)&gain, 0);
}
