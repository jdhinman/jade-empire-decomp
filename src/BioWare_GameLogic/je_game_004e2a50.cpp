// Function: je_game_004e2a50
// Address:  0x004e2a50 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:16.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2a50
/*
 * Notes:
 * Function sub_004e2a50 (0x004e2a50, 161 bytes, BioWare_GameLogic.cpp) is the virtual destructor of a polymorphic game/audio object derived from a 0x40-byte base class (base destructor je_audio_00676e80 at +0x00). ABI & Layout: Uses MSVC x86 __thiscall (this in ECX, 0 stack args) with /EHsc SEH frame setup (fs:0x0) and /Oy frame-pointer omission, spilling this to [esp+0x4] for unwind funclets. Offset +0x00 holds the vtable pointer (restored at destructor entry); +0x34 holds a tracked handle/pointer; +0x40 holds a 4-byte owned buffer wrapper whose inlined destructor checks for null and invokes operator delete[] (je_crt_006b2306, __cdecl); offsets +0x44, +0xa0, and +0xfc hold three contiguous 0x5c-byte audio subobjects destroyed in reverse declaration order via je_audio_006766e0. EH States & Edge Cases: The destructor body executes at EH state 4 and, if [this+0x34] is non-null, calls a global manager singleton (__thiscall je_crt_00678250) passing &this->m_pTrackedHandle. States then step down 3 -> 2 -> 1 -> 0 -> -1 across the three 0x5c subobjects, the +0x40 buffer wrapper (which must remain potentially throwing under /EHsc so the state-0 store is emitted), and the base class destructor. Null values at +0x34 or +0x40 safely bypass their respective unregister/delete paths.
 */

#include "je_common.h"

struct CResourceManager {
    void Unregister(void** pEntry);
};

extern CResourceManager* g_pResourceManager;

struct CAudioSubObject {
    uint8_t m_data[0x5c];
    ~CAudioSubObject();
};

struct COwnedPtr {
    char* m_ptr;
    ~COwnedPtr() {
        if (m_ptr != 0) {
            delete[] m_ptr;
        }
    }
};

class CAudioBase {
public:
    uint8_t m_pad04[0x30];
    void* m_pTrackedHandle;
    uint8_t m_pad38[0x08];
    virtual ~CAudioBase();
};

class sub_004e2a50 : public CAudioBase {
public:
    COwnedPtr m_pBuffer;
    CAudioSubObject m_slot0;
    CAudioSubObject m_slot1;
    CAudioSubObject m_slot2;
    virtual ~sub_004e2a50();
};

sub_004e2a50::~sub_004e2a50() {
    if (m_pTrackedHandle != 0) {
        g_pResourceManager->Unregister(&m_pTrackedHandle);
    }
}
