// Function: je_audio_00675fc0
// Address:  0x00675fc0 (328 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:41:41.201Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00675fc0
/*
 * Notes:
 * Sound-mixer update pass, called once per frame from the engine's audio update. Two global channel tables of 256 records each, stride 0x328, are walked; a record is laid out as {SndObj** m_ppObj; unsigned int m_flags; int m_nCount; ...; int m_nUnk40} and the walker keeps its cursor eight bytes into the record, which is why the field reads show up as [cur-8], [cur-4], [cur] and [cur+0x38]. A record is skipped when its count, its object array or the gate field at +0x40 is null. For every live object the callback at vtable slot 0x24 is invoked as __stdcall(obj, &pOut), where pOut is an uninitialised local used only as the callee's output slot, and then a packed 32-bit command is handed to SndQueuePatch. In the first table the packet is (index << 28) | (slot & 0xFFFF) | 0x10000, a voice-allocate class. In the second table the packet is ((kind & 0xFFF) | (index << 12)) << 16 | (slot & 0xFFFF), where kind is 2, or 18 when bit 0x10 of the record flags is set, i.e. the flag marks a channel whose buffer is being re-queued. The whole pass runs under one global critical section and is skipped when the sound-disabled flag equals 1 or the driver pointer is null. The packet fields are indices and small enums consumed by the engine's own voice bookkeeping, so a mod can change which channels are serviced by editing the record counts/flags in the tables.
 */

#include "je_common.h"

typedef struct _RTL_CRITICAL_SECTION RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION* lpcs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION* lpcs);

extern int g_sndDisabled;
extern int* g_sndDriver;
extern RTL_CRITICAL_SECTION g_sndCS;

struct SndMixer;
struct SndVtbl;

struct SndObj {
    const SndVtbl* m_pVtbl;
};

struct SndVtbl {
    void* m_pSlot0;
    void* m_pSlot1;
    void* m_pSlot2;
    void* m_pSlot3;
    void* m_pSlot4;
    void* m_pSlot5;
    void* m_pSlot6;
    void* m_pSlot7;
    void* m_pSlot8;
    void (__stdcall* m_pfnPatch)(SndObj* pObj, SndMixer** ppSelf);
};

struct SndChannel {
    SndObj** m_ppObj;
    unsigned int m_flags;
    int m_nCount;
    unsigned char m_pad0[0x34];
    int m_nUnk40;
    unsigned char m_pad1[0x328 - 0x44];
};

extern SndChannel g_sndChannelsA[];
extern SndChannel g_sndChannelsEndA;
extern SndChannel g_sndChannelsB[];
extern SndChannel g_sndChannelsEndB;

extern "C" void SndQueuePatch(unsigned int packet);

struct SndMixer {
    void Update();
};

void SndMixer::Update()
{
    SndMixer* pOut;   // out-parameter of the patch callback below; never read back here

    if (g_sndDisabled == 1 || g_sndDriver == 0)
        return;

    EnterCriticalSection(&g_sndCS);

    int nSlot = 0;
    int* pCur = (int*)((char*)g_sndChannelsA + 8);
    int* pEnd = (int*)((char*)&g_sndChannelsEndA + 8);
    do {
        SndChannel* pChan = (SndChannel*)((char*)pCur - 8);
        if (pChan->m_nCount != 0 && pChan->m_ppObj != 0 && pChan->m_nUnk40 != 0) {
            for (int i = 0; i < pChan->m_nCount; i++) {
                if ((pChan->m_flags & 0x10) == 0 || i == 0) {
                    if (pChan->m_ppObj[i] != 0) {
                        pChan->m_ppObj[i]->m_pVtbl->m_pfnPatch(pChan->m_ppObj[i], &pOut);
                        SndQueuePatch((i << 28) | (nSlot & 0xFFFF) | 0x10000);
                    }
                }
            }
        }
        pCur = (int*)((char*)pCur + 0x328);
        nSlot++;
    } while ((int)pCur < (int)pEnd);

    nSlot = 0;
    pCur = (int*)((char*)g_sndChannelsB + 8);
    pEnd = (int*)((char*)&g_sndChannelsEndB + 8);
    do {
        SndChannel* pChan = (SndChannel*)((char*)pCur - 8);
        if (pChan->m_nCount != 0 && pChan->m_ppObj != 0 && pChan->m_nUnk40 != 0) {
            for (int j = 0; j < pChan->m_nCount; j++) {
                if ((pChan->m_flags & 0x10) == 0 || j == 0) {
                    if (pChan->m_ppObj[j] != 0) {
                        pChan->m_ppObj[j]->m_pVtbl->m_pfnPatch(pChan->m_ppObj[j], &pOut);
                        int kind = 2;
                        if ((pChan->m_flags & 0x10) != 0)
                            kind = 18;
                        SndQueuePatch(((kind & 0xFFF) | (j << 12)) << 16 | (nSlot & 0xFFFF));
                    }
                }
            }
        }
        pCur = (int*)((char*)pCur + 0x328);
        nSlot++;
    } while ((int)pCur < (int)pEnd);

    LeaveCriticalSection(&g_sndCS);
}
