// Function: je_anim_0056dff0
// Address:  0x0056dff0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:24.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056dff0
/*
 * Notes:
 * Animation controller method ApplyAnim, forwarded from actor code at 0x0055ed30. The ABI is __thiscall with a 12-byte AnimDescriptor passed by value, so the callee destroys that argument and returns with ret 0xc. On entry the method sets the busy flag at +0x1000, then copies the descriptor into the nested field at m_pInner+0x08 through an assign helper. It next calls an internal finish routine on this and sets the completion flag at +0x1014. The EH frame exists solely because the by-value descriptor has a destructor; state 0 covers the body and state -1 is stored before the argument destructor. Mods that change AnimDescriptor size must also change every caller that copy-constructs the 12-byte temporary. The inner pointer at +0xff8 is assumed non-null; this method does not check it. Flag writes are plain dword stores of 1 and are the observable side effects besides the descriptor copy.
 */

class AnimDescriptor_0056dff0 {
public:
    unsigned int a;
    unsigned int b;
    unsigned int c;
    AnimDescriptor_0056dff0(const AnimDescriptor_0056dff0& other);
    ~AnimDescriptor_0056dff0();
    void AssignFrom(const AnimDescriptor_0056dff0* other);
};
class Inner_0056dff0 {
public:
    unsigned char pad[8];
    AnimDescriptor_0056dff0 m_desc;
};
class Cls_0056dff0 {
public:
    unsigned char pad00[0xff8];
    Inner_0056dff0* m_pInner;
    unsigned char pad_ffc[0x1000 - 0xffc];
    unsigned int m_nFlag1000;
    unsigned char pad_1004[0x1014 - 0x1004];
    unsigned int m_nFlag1014;
    void ApplyAnim(AnimDescriptor_0056dff0 anim);
    void Finish();
};
void Cls_0056dff0::ApplyAnim(AnimDescriptor_0056dff0 anim) {
    m_nFlag1000 = 1;
    m_pInner->m_desc.AssignFrom(&anim);
    Finish();
    m_nFlag1014 = 1;
}
