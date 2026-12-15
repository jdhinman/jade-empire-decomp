// Function: je_audio_00676320
// Address:  0x00676320 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:22:36.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676320
/*
 * Notes:
 * Role & Subsystem:
 * CSoundEmitter::UpdateOwnerAudio() (Audio_Vorbis_Sound.cpp) synchronizes an audio emitter's state with its owning creature object. It resolves the emitter's stored owner object ID through the global game object array, verifies the owner is a CCreature, increments the emitter's update counter, and notifies the creature via a virtual audio-update callback.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 0 stack arguments, plain ret).
 * - CSoundEmitter: uint32_t m_oidOwner at offset +0x2C; int m_nUpdateCount at offset +0x44; int m_nParamA at offset +0x48; int m_nParamB at offset +0x4C.
 * - Global singleton g_pGameServer (CGameServer*): holds CGameObjectArray* m_pObjectArray at offset +0xA0, accessed via inline getter GetObjectArray().
 * - CGameObjectArray::GetObjectById(const uint32_t&): resolves an object ID reference to a CGameObject*.
 * - CGameObject: virtual AsCreature() at vtable offset +0x18 (slot 6).
 * - CCreature: virtual OnSoundEmitterUpdate(int*, int*) at vtable offset +0x144 (slot 81).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Copies m_oidOwner into a stack local and passes its reference to g_pGameServer->GetObjectArray()->GetObjectById(oidOwner). If the lookup returns NULL or AsCreature() returns NULL, the function returns without modifying the emitter. Otherwise, it increments m_nUpdateCount by 1 and calls pCreature->OnSoundEmitterUpdate(&m_nParamA, &m_nParamB).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) allocates a 4-byte stack slot via push ecx for oidOwner and saves this in ESI. Inlining CGameServer::GetObjectArray() binds g_pGameServer to ECX before taking lea edx, [esp+0x4] for oidOwner, allowing mov ecx, [ecx+0xa0] to schedule ahead of push edx without register conflict.
 */

struct CCreature {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void OnSoundEmitterUpdate(int* pParamA, int* pParamB);
};

struct CGameObject {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual CCreature* AsCreature();
};

struct CGameObjectArray {
    CGameObject* GetObjectById(const uint32_t& oidObject);
};

struct CGameServer {
    unsigned char m_pad00[0xA0];
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() const { return m_pObjectArray; }
};

extern CGameServer* g_pGameServer;

struct CSoundEmitter {
    unsigned char m_pad00[0x2C];
    uint32_t m_oidOwner;
    unsigned char m_pad30[0x14];
    int m_nUpdateCount;
    int m_nParamA;
    int m_nParamB;

    void UpdateOwnerAudio();
};

void CSoundEmitter::UpdateOwnerAudio() {
    uint32_t oidOwner = m_oidOwner;
    CGameObject* pObj = g_pGameServer->GetObjectArray()->GetObjectById(oidOwner);
    if (pObj != 0) {
        CCreature* pCreature = pObj->AsCreature();
        if (pCreature != 0) {
            m_nUpdateCount += 1;
            pCreature->OnSoundEmitterUpdate(&m_nParamA, &m_nParamB);
        }
    }
}
