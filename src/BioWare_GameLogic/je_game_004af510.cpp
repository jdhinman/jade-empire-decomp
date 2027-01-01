// Function: je_game_004af510
// Address:  0x004af510 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:09.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004af510
/*
 * Notes:
 * The destructor at 0x004AF510 tears down a 0x1C-byte pending-state record used by the state controller. It owns two heap buffers whose pointers sit at +0x08 and +0x14, matching two 12-byte arrays with the payload pointer at +8 of each array. Destruction runs in reverse declaration order: free +0x14 first, then +0x08, skipping nulls. Callers destroy and delete the pending record after applying or rejecting staged updates. Modders extending the record must preserve those pointer offsets or the unwind path will free the wrong fields. The destructor is thiscall with a plain ret and an SEH frame for the member unwind states.
 */

#include "je_common.h"

struct PtrOwner {
    void* p;
    ~PtrOwner() {
        if (p != 0) {
            delete p;
        }
    }
};

struct PendingState {
    char pad00[8];
    PtrOwner a;
    char pad0c[8];
    PtrOwner b;
    int index;
    ~PendingState();
};

PendingState::~PendingState() {}
