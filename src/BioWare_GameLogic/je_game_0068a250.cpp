// Function: je_game_0068a250
// Address:  0x0068a250 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:06.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a250
/*
 * Notes:
 * This is the virtual destructor of a BioWare game-logic object. On entry it restores the derived vtable, then calls Reset(1) on the embedded audio/voice member located at this+0xF4. After that flush, the compiler-generated teardown destroys the same member and finally the polymorphic base. The SEH frame exists because both the member and the base have non-trivial destructors, so a throw during Reset still unwinds the member. Modders who replace the audio member must keep the +0xF4 offset and the Reset(1) flush; skipping the flush leaves a live voice attached after the object is gone. The pad from +0x04 to +0xF3 is opaque payload and must stay 0xF0 bytes so the member lands on the observed offset. Callers include the scalar deleting destructor path, so heap objects of this type go through this body before operator delete.
 */

#include "je_common.h"
class C68a250Base {
public:
    virtual ~C68a250Base();
};
class C68a250Member {
public:
    void Reset(int bFlush);
    ~C68a250Member();
};
class C68a250 : public C68a250Base {
public:
    unsigned char m_pad[0xf0];
    C68a250Member m_audio;
    virtual ~C68a250();
};
C68a250::~C68a250() {
    m_audio.Reset(1);
}
