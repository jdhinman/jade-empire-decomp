// Function: je_crt_004fbf10
// Address:  0x004fbf10 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:42.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbf10
/*
 * Notes:
 * Constructor sub_004fbf10 (VA 0x004FBF10, 153 bytes, __thiscall, ret 0x4, called from je_crt_004fbfb0) initializes a 0xA4-byte (164-byte) object derived from a 0x34-byte base subobject with a non-trivial destructor (~BaseState). Struct layout: +0x00/+0x04 zeroed; +0x08/+0x0C initialized to 1; +0x10 zeroed; +0x14 initialized to 1; +0x18 stores the 4-byte HandleValue argument copied via a self-address-guarded copy constructor (comparing &m_handle18 against the by-value parameter slot [esp+0x1c]); +0x1C..+0x30 (six 32-bit fields) zeroed. Following the base subobject, MSVC /EHsc transitions the SEH unwind state from -1 to 0 (mov [esp+0x14], 0) so ~BaseState() runs if any later member constructor throws, while saving `this` in the 4-byte stack slot reserved by `push ecx`. Subsequent members are constructed in declaration order without additional EH state transitions (trivial destructors): two 16-byte CResRef-like members at +0x34 and +0x44 initialized via je_res_00654d20, a zeroed 32-bit field at +0x54, a 0x44-byte embedded subobject at +0x58 initialized via je_game_00479fc0, and two trailing zeroed 32-bit fields at +0x9C and +0xA0. Passing HandleValue by const reference to the inline BaseState constructor avoids an extra 4-byte temporary copy on the stack and preserves exact stack offsets and instruction scheduling. Edge cases: if &m_handle18 equals the parameter address, the copy is skipped; the constructor always returns `this` in EAX after restoring fs:0x0.
 */

#include "je_common.h"

struct HandleValue {
    uint32_t m_value;
    HandleValue(const HandleValue& other) {
        if (this != &other) {
            m_value = other.m_value;
        }
    }
};

struct ResRefMember {
    char m_resRef[16];
    ResRefMember();
};

struct GameSubObject {
    uint32_t m_data[17];
    GameSubObject();
};

struct BaseState {
    uint32_t m_field00;
    uint32_t m_field04;
    uint32_t m_field08;
    uint32_t m_field0C;
    uint32_t m_field10;
    uint32_t m_field14;
    HandleValue m_handle18;
    uint32_t m_field1C;
    uint32_t m_field20;
    uint32_t m_field24;
    uint32_t m_field28;
    uint32_t m_field2C;
    uint32_t m_field30;

    BaseState(const HandleValue& h)
        : m_field00(0), m_field04(0), m_field08(1), m_field0C(1),
          m_field10(0), m_field14(1), m_handle18(h),
          m_field1C(0), m_field20(0), m_field24(0),
          m_field28(0), m_field2C(0), m_field30(0)
    {}
    ~BaseState();
};

struct sub_004fbf10 : public BaseState {
    ResRefMember m_resRef34;
    ResRefMember m_resRef44;
    uint32_t m_field54;
    GameSubObject m_subObj58;
    uint32_t m_field9C;
    uint32_t m_fieldA0;

    sub_004fbf10(HandleValue h);
};

sub_004fbf10::sub_004fbf10(HandleValue h)
    : BaseState(h), m_field54(0), m_field9C(0), m_fieldA0(0)
{
}
