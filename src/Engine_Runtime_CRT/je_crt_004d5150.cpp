// Function: je_crt_004d5150
// Address:  0x004d5150 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:25:17.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5150
/*
 * Notes:
 * Role & Subsystem:
 * CChannelPool::ClearAllChannels() (Engine_Runtime_CRT.cpp) tears down all active channel/object entries in a fixed-stride slot table. For each active slot up to m_nSlotCount, it notifies the owned polymorphic object to release its state with flag 0xFE, deletes the object through its virtual deleting destructor, and clears the slot pointer to NULL.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this pointer in ECX, 0 stack arguments, plain ret).
 * - CChannelPool: array of SChannelSlot entries starting at offset +0x458 with element stride 0x74 (116 bytes); signed 32-bit int m_nSlotCount at offset +0x1F24.
 * - SChannelSlot (0x74 bytes): CManagedChannel* m_pChannel at offset +0x00 followed by 0x70 bytes of per-slot metadata.
 * - CManagedChannel: virtual destructor ~CManagedChannel() at vtable offset +0x04 (slot 1, invoked with scalar deleting flag 1) and virtual ReleaseState(int nFlags) at vtable offset +0x4C (slot 19).
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Loops i from 0 to m_nSlotCount - 1. If m_nSlotCount <= 0, exits immediately without pushing ESI. In each iteration, if m_aSlots[i].m_pChannel is non-null, calls ReleaseState(0xFE). Then invokes delete m_aSlots[i].m_pChannel (which performs its own null check before calling the virtual deleting destructor at vtable+0x04) and resets m_aSlots[i].m_pChannel to NULL. Because m_nSlotCount is reloaded on every loop iteration, any re-entrant mutation to m_nSlotCount during ReleaseState or destruction is observed.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) keeps this in EBX, the loop index in EDI, and strength-reduces &m_aSlots[i].m_pChannel into a walking pointer ESI initialized to [ebx+0x458] and stepped by add esi, 0x74. ESI is pushed only after the initial m_nSlotCount <= 0 guard passes.
 */

struct CManagedChannel {
    virtual void Slot00();
    virtual ~CManagedChannel();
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
    virtual void ReleaseState(int nFlags);
};

struct SChannelSlot {
    CManagedChannel* m_pChannel;
    unsigned char m_pad04[0x70];
};

struct CChannelPool {
    unsigned char m_pad00[0x458];
    SChannelSlot m_aSlots[58];
    unsigned char m_pad1EA0[0x84];
    int m_nSlotCount;

    void ClearAllChannels();
};

void CChannelPool::ClearAllChannels() {
    for (int i = 0; i < m_nSlotCount; ++i) {
        if (m_aSlots[i].m_pChannel != 0) {
            m_aSlots[i].m_pChannel->ReleaseState(0xFE);
        }
        delete m_aSlots[i].m_pChannel;
        m_aSlots[i].m_pChannel = 0;
    }
}
