// Function: je_game_00683480
// Address:  0x00683480 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:15:59.355Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00683480
/*
 * Notes:
 * CMiniGame::~CMiniGame() (VA 0x00683480, 323 bytes) is the non-deleting destructor for the minigame area controller in BioWare_GameLogic.cpp, invoked by the scalar/vector deleting destructor at 0x00685780. CMiniGame derives from the polymorphic base class CBaseArea (vtable 0x006ee4cc, empty virtual destructor and four pure virtual area callbacks) and installs its own vtable (0x007139b4) on entry.
 * 
 * Destruction proceeds in two phases. First, the explicit destructor body releases two heap-allocated arrays of polymorphic objects via delete[] if non-null and zeroes each pointer: m_pTracks at offset 0x032c and m_pEnemies at offset 0x0444. It then calls CMiniGame::UnloadResources() (0x00681b70) to release minigame data files loaded from HD0:\Data\.
 * 
 * Second, MSVC 7.1 emits reverse-order EH-unwound member destruction across 10 unwind states (states 9 down to 0): an inline-destructed buffer at 0x2ac18 (freeing its heap pointer if non-null), two sound objects at 0x2ab4c and 0x2aaf0 (dtor 0x006766e0), two 12-byte pointer arrays at 0x2aae4 and 0x2aad4 (dtor 0x005a1a50), an ambient sound object at 0x20de4 (dtor 0x006766e0), the 0x2099c-byte minigame world container at 0x0448 (dtor 0x00682f60), the resource object at 0x0334 (dtor 0x00651550), and a 64-element array of 12-byte pointer arrays at 0x0004 via __ehvec_dtor (0x006b2816). Finally, the inlined base destructor restores the CBaseArea vtable pointer before unwinding the SEH frame.
 */

#include "je_common.h"

class CBaseArea {
public:
    virtual ~CBaseArea() {}
    virtual void OnAreaEventA() = 0;
    virtual void OnAreaEventB() = 0;
    virtual void OnAreaEventC() = 0;
    virtual void OnAreaEventD() = 0;
};

class CMiniGameTrack {
public:
    virtual ~CMiniGameTrack();
};

class CMiniGameEnemy {
public:
    virtual ~CMiniGameEnemy();
};

class CExoPointerArray {
public:
    void** m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;
    ~CExoPointerArray();
};

class CExoInlineBuffer {
public:
    char* m_pData;
    int32_t m_nNum;
    int32_t m_nArraySize;
    ~CExoInlineBuffer() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CMiniGameResource {
public:
    uint8_t m_data[0x110];
    ~CMiniGameResource();
};

class CMiniGameWorld {
public:
    uint8_t m_data[0x2099c];
    ~CMiniGameWorld();
};

class CMiniGameSound {
public:
    uint8_t m_data[0x5c];
    ~CMiniGameSound();
};

class CMiniGame : public CBaseArea {
public:
    CExoPointerArray m_arrBuckets[64];       // 0x00004 .. 0x00304
    uint8_t m_pad0304[0x28];                 // 0x00304 .. 0x0032c
    CMiniGameTrack* m_pTracks;               // 0x0032c
    uint32_t m_nField0330;                   // 0x00330
    CMiniGameResource m_resLayout;           // 0x00334 .. 0x00444
    CMiniGameEnemy* m_pEnemies;              // 0x00444
    CMiniGameWorld m_world;                  // 0x00448 .. 0x20de4
    CMiniGameSound m_soundAmbient;           // 0x20de4 .. 0x20e40
    uint8_t m_pad20e40[0x9c94];              // 0x20e40 .. 0x2aad4
    CExoPointerArray m_arrProjectiles;       // 0x2aad4 .. 0x2aae0
    uint32_t m_nField2ae0;                   // 0x2aae0
    CExoPointerArray m_arrEffects;           // 0x2aae4 .. 0x2aaf0
    CMiniGameSound m_soundMusic;             // 0x2aaf0 .. 0x2ab4c
    CMiniGameSound m_soundVoice;             // 0x2ab4c .. 0x2aba8
    uint8_t m_pad2aba8[0x70];                // 0x2aba8 .. 0x2ac18
    CExoInlineBuffer m_bufState;             // 0x2ac18

    void UnloadResources();

    virtual ~CMiniGame();
    virtual void OnAreaEventA() {}
    virtual void OnAreaEventB() {}
    virtual void OnAreaEventC() {}
    virtual void OnAreaEventD() {}
};

CMiniGame::~CMiniGame() {
    if (m_pTracks) {
        delete[] m_pTracks;
        m_pTracks = 0;
    }
    if (m_pEnemies) {
        delete[] m_pEnemies;
        m_pEnemies = 0;
    }
    UnloadResources();
}
