// Function: je_crt_004cb150
// Address:  0x004cb150 (493 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:30:57.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cb150
/*
 * Notes:
 * Role & Subsystem: CServerCreature::~CServerCreature (Engine_Runtime_CRT.cpp) is the virtual destructor for the server-side creature object, releasing heap-allocated navigation/pathing buffers, dynamic perception and looping-sound subobjects, and unwinding all 14 embedded member subobjects before invoking CServerObject::~CServerObject.
 * 
 * Key Class Offsets & Layout:
 * - Base CServerObject (+0x000, size 0x68, virtual destructor).
 * - Embedded subobjects with non-inline destructors: m_actionQueue (+0x068), m_combatState (+0x080), m_movement (+0x1A0), m_animState (+0x1E8), m_effects (+0x1F8), m_combatAI (+0x400), m_sScriptName (+0x564, CExoString), and m_aVoiceChannels[1] (+0x6A4, CSoundObject[1], size 0x5C, destroyed via __ehvec_dtor).
 * - Embedded CExoArrayList<int> members (inlined delete[] m_pElements): m_arrSpellQueue (+0x380), m_arrTargets (+0x464), m_arrStyles (+0x678), m_arrTechniques (+0x688), and m_arrGems (+0x698).
 * - Embedded CDialogueProfile (+0x39C): inline destructor unwinding two CExoString fields at +0x1C and +0x00 (nested EH state 0x0F -> 0x06).
 * - Heap pointers freed in destructor body: m_pNavBuffer (+0x3E8, free), m_pPathBuffer (+0x3E4, free), m_pPerceptionList (+0x550, delete), and m_pLoopingSound (+0x700, delete).
 * 
 * Algorithm & Compiler Codegen Notes:
 * Restores the CServerCreature vtable, sets EH state 0x0E, invokes Cleanup(), frees the two C heap buffers and resets them to NULL, deletes m_pPerceptionList (zeroing +0x550) and m_pLoopingSound, then steps EH states 0x0D down to 0x00 before chaining to ~CServerObject at state -1.
 */

#include <stdlib.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    ~CExoString();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CActionQueue {
public:
    unsigned char m_data[0x18];
    ~CActionQueue();
};

class CCombatState {
public:
    unsigned char m_data[0x120];
    ~CCombatState();
};

class CMovementController {
public:
    unsigned char m_data[0x48];
    ~CMovementController();
};

class CAnimationState {
public:
    unsigned char m_data[0x10];
    ~CAnimationState();
};

class CEffectTracker {
public:
    unsigned char m_data[0x188];
    ~CEffectTracker();
};

class CDialogueProfile {
public:
    CExoString m_sName;
    unsigned char m_pad0C[0x10];
    CExoString m_sPortrait;

    ~CDialogueProfile() {}
};

class CCombatAI {
public:
    unsigned char m_data[0x64];
    ~CCombatAI();
};

class CSoundObject {
public:
    unsigned char m_data[0x5c];
    ~CSoundObject();
};

class CServerObject {
public:
    unsigned char m_baseData[0x64];

    virtual ~CServerObject();
};

class CServerCreature : public CServerObject {
public:
    CActionQueue m_actionQueue;            // +0x068
    CCombatState m_combatState;            // +0x080
    CMovementController m_movement;        // +0x1a0
    CAnimationState m_animState;           // +0x1e8
    CEffectTracker m_effects;              // +0x1f8
    CExoArrayList<int> m_arrSpellQueue;    // +0x380
    unsigned char m_pad38C[0x10];          // +0x38c
    CDialogueProfile m_dialogueProfile;    // +0x39c
    unsigned char m_pad3C4[0x20];          // +0x3c4
    void* m_pPathBuffer;                   // +0x3e4
    void* m_pNavBuffer;                    // +0x3e8
    unsigned char m_pad3EC[0x14];          // +0x3ec
    CCombatAI m_combatAI;                  // +0x400
    CExoArrayList<int> m_arrTargets;       // +0x464
    unsigned char m_pad470[0xe0];          // +0x470
    CExoArrayList<int>* m_pPerceptionList; // +0x550
    unsigned char m_pad554[0x10];          // +0x554
    CExoString m_sScriptName;              // +0x564
    unsigned char m_pad570[0x108];         // +0x570
    CExoArrayList<int> m_arrStyles;        // +0x678
    unsigned char m_pad684[0x04];          // +0x684
    CExoArrayList<int> m_arrTechniques;    // +0x688
    unsigned char m_pad694[0x04];          // +0x694
    CExoArrayList<int> m_arrGems;          // +0x698
    CSoundObject m_aVoiceChannels[1];      // +0x6a4
    CSoundObject* m_pLoopingSound;         // +0x700

    void Cleanup();
    virtual ~CServerCreature();
};

CServerCreature::~CServerCreature() {
    Cleanup();

    if (m_pNavBuffer != 0) {
        free(m_pNavBuffer);
        m_pNavBuffer = 0;
    }

    if (m_pPathBuffer != 0) {
        free(m_pPathBuffer);
        m_pPathBuffer = 0;
    }

    if (m_pPerceptionList != 0) {
        delete m_pPerceptionList;
    }
    m_pPerceptionList = 0;

    if (m_pLoopingSound != 0) {
        delete m_pLoopingSound;
    }
}
