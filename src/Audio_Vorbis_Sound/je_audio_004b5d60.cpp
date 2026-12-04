// Function: je_audio_004b5d60
// Address:  0x004b5d60 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:28:06.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_004b5d60
/*
 * Notes:
 * Audio subsystem constructor in Audio_Vorbis_Sound.cpp at VA 0x004b5d60 (95 bytes). __thiscall: this in ECX, returned in EAX. Installs an SEH frame because the base/first-member constructor may throw; derived body executes under EH state 0. Layout: base vtable at +0x00, 0x3c bytes padding, float field at +0x40 initialized to 0x42340000 (45.0f), int field at +0x44 zeroed, embedded member object at +0x48 whose init method (je_game_004e26c0) is called. Then invokes a method on this (je_game_004d8120). Base/first-member constructor is je_game_004d8030. Caller: je_anim_0045ec30. Modding: the float constant and member init order directly affect codegen ordering; preserving the SEH frame is required for exception safety and binary match. Changing field types or offsets will break the 100% match.
 */

struct Base {
    virtual void vf();
    Base();
    virtual ~Base();
};

struct Member {
    void init();
};

struct Class : Base {
    char pad[0x3c];
    int32_t f40;
    int32_t f44;
    Member m48;
    void method18();
    Class();
};

Class::Class() {
    m48.init();
    f40 = 0x42340000;
    f44 = 0;
    method18();
}
