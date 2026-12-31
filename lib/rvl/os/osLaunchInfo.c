typedef unsigned int u32;

u32 OSGetLaunchCode(void) { return *(volatile u32*)0x8000318C; }
u32 OSGetReturnCode(void) { return *(volatile u32*)0x80003190; }
