#include "match.h"

// FUNCTION 0x40B180
void *mem_lock(HGLOBAL h)
{
    return GlobalLock(h);
}

// FUNCTION 0x40B190
void *mem_wire(HGLOBAL h)
{
    return GlobalWire(h);
}

// FUNCTION 0x40B1A0
void mem_unlock(HGLOBAL h)
{
    GlobalUnlock(h);
}

// FUNCTION 0x40B1B0
void mem_unwire(HGLOBAL h)
{
    GlobalUnWire(h);
}
