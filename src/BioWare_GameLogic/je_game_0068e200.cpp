// Function: je_game_0068e200
// Address:  0x0068e200 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:34.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e200
/*
 * Notes:
 * CMiniGameEnemyTemplate constructor at 0x0068E200 initializes the 0x54-byte shooting-minigame enemy record. It default-constructs four engine strings: m_sName at +0x00, m_sFireSound at +0x20, m_sModelName at +0x34, and m_sDeathSound at +0x44. Integer and float fields are left uninitialized here; LoadEnemyTemplates later fills hit points, model type, damage, scale, and pickup type from mgenemies.2da. SEH states advance after each string so a throwing later constructor unwinds earlier strings. Modders adding fields must keep the 0x54 stride used by the template array. The constructor is thiscall and returns this in EAX.
 */

#include "je_common.h"

class BioString {
public:
    char* m_sString;
    unsigned m_nBufferLength;
    unsigned m_nAllocated;
    BioString();
    ~BioString();
};

class CMiniGameEnemyTemplate {
public:
    BioString m_sName;
    int m_nHitPoints;
    int m_nPoints;
    int m_nModelType;
    int m_nWeaponType;
    int m_nFireRate;
    BioString m_sFireSound;
    int m_nDamage;
    int m_nArmor;
    BioString m_sModelName;
    float m_fScale;
    BioString m_sDeathSound;
    int m_nPickupType;
    CMiniGameEnemyTemplate();
};

CMiniGameEnemyTemplate::CMiniGameEnemyTemplate() {}
