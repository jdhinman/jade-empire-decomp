// Function: je_anim_00455bb0
// Address:  0x00455bb0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:38.368Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00455bb0
/*
 * Notes:
 * AnimCmd is the 0x2c-byte animation/game command object allocated by several script VM handlers. The constructor forwards the last two stack arguments to the 0x18-byte base, writes the derived vtable, stores the command type as a word at +0x18, samples GetTime into both +0x20 and +0x24, and saves the remaining integer parameter at +0x28. Callers typically construct with type 0 or 2 and then dispatch the command. Modders adding fields must keep the 0x2c allocation size used by operator new at the call sites. The duplicated timestamp is the start/current time pair later update logic reads.
 */

class AnimCmdBase {
public:
    char pad[0x14];
    AnimCmdBase(int a, int b);
    virtual ~AnimCmdBase();
};
class AnimCmd : public AnimCmdBase {
public:
    unsigned short m_nType;
    unsigned short m_nPad1a;
    int m_nPad1c;
    float m_fTime0;
    float m_fTime1;
    int m_nParam;
    float GetTime();
    AnimCmd(int nType, int nParam, int a, int b);
};
AnimCmd::AnimCmd(int nType, int nParam, int a, int b)
    : AnimCmdBase(b, a) {
    m_nType = (unsigned short)nType;
    float t = GetTime();
    m_fTime0 = t;
    m_fTime1 = t;
    m_nParam = nParam;
}
