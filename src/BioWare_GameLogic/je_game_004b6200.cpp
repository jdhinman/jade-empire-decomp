// Function: je_game_004b6200
// Address:  0x004b6200 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:47.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6200
/*
 * Notes:
 * PlayNamedSound is a cdecl helper that constructs a temporary CExoString from a global literal name and asks the sound player embedded at offset +0x1f8 of the third argument to play that name with variation index -1. The first two stack arguments are unused by this function. The temporary lives in a 12-byte EH-guarded local and is destroyed after the play call returns. Because variation -1 is passed, the player selects its default or first variation. Modders redirecting this sound should change the global name string or the +0x1f8 player subobject, and callers must keep the owner pointer in the third argument slot.
 */

extern const char g_szSoundName[];
struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    CExoString(const char* s);
    ~CExoString();
};
struct SoundPlayer {
    void Play(CExoString* pName, int nVariation);
};
struct SoundOwner {
    char m_pad[0x1f8];
    SoundPlayer m_player;
};
void PlayNamedSound(int nA, int nB, SoundOwner* pOwner) {
    CExoString s(g_szSoundName);
    pOwner->m_player.Play(&s, -1);
}
