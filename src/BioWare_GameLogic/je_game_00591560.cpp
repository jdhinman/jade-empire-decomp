// Function: je_game_00591560
// Address:  0x00591560 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:45:57.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591560
/*
 * Notes:
 * SetThreshold writes the controller threshold at +0x1484 and immediately pushes the new value into the two update channels at +0xe2c and +0x101c. Those channels sit on a 0x1f0-byte stride that also covers the later channels at +0x120c and +0x13fc used by the sibling routine at 0x005914c0. Unlike that sibling, this setter always updates channel0 and channel1 and does not compare against the previous threshold. The integer argument is wrapped in a 12-byte stack object constructed by the int conversion constructor and destroyed on the way out; Apply receives that object by const reference. If Apply throws, the SEH handler still destroys the stack object. Mods that change the threshold should call this setter rather than writing +0x1484 alone, otherwise the two channels keep the previous value. The method is thiscall with one stack argument and returns with ret 4.
 */

struct CUpdateParam {
    unsigned m_data[3];
    CUpdateParam(int value);
    ~CUpdateParam();
};
struct CUpdateChannel {
    unsigned char m_state[0x88];
    void Apply(const CUpdateParam& param);
};
struct CGameLogicController {
    unsigned char m_pad0[0xe2c];
    CUpdateChannel m_channel0;
    unsigned char m_pad1[0x101c - 0xe2c - 0x88];
    CUpdateChannel m_channel1;
    unsigned char m_pad2[0x1484 - 0x101c - 0x88];
    int m_threshold;
    void SetThreshold(int value);
};
void CGameLogicController::SetThreshold(int value) {
    CUpdateParam param(value);
    m_threshold = value;
    m_channel0.Apply(param);
    m_channel1.Apply(param);
}
