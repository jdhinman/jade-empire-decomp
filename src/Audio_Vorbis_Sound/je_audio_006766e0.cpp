// Function: je_audio_006766e0
// Address:  0x006766e0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:30:57.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006766e0
/*
 * Notes:
 * CAudioChannel::~CAudioChannel is the non-virtual destructor for an audio channel/stream object. It installs an EH guard at state 0, invokes Stop(1) to halt active playback, and deletes two owned polymorphic child objects at +0x48 (m_pObj48) and +0x4c (m_pObj4C) via their virtual scalar deleting destructors (vtable slot 0 with flag 1). If the ownership flag at +0x58 (m_bOwnsExtra) is non-zero, it additionally deletes the polymorphic child pointers at +0x50 (m_pObj50) and +0x54 (m_pObj54). Finally, it resets the EH state to -1 and destroys the embedded CExoString member at +0x30. Modders injecting custom audio buffers or shared streams into +0x50/+0x54 must ensure m_bOwnsExtra (+0x58) is cleared if those objects are externally owned.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

class CAudioChild {
public:
    virtual ~CAudioChild();
};

class CAudioChannel {
public:
    uint8_t m_pad00[0x30];
    CExoString m_s30;
    uint8_t m_pad3C[0x0c];
    CAudioChild* m_pObj48;
    CAudioChild* m_pObj4C;
    CAudioChild* m_pObj50;
    CAudioChild* m_pObj54;
    int32_t m_bOwnsExtra;

    void Stop(int32_t flag);
    ~CAudioChannel();
};

CAudioChannel::~CAudioChannel() {
    Stop(1);
    delete m_pObj48;
    delete m_pObj4C;
    if (m_bOwnsExtra != 0) {
        delete m_pObj50;
        delete m_pObj54;
    }
}
