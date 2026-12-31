extern "C" {
extern char lbl_1_bss_4CA0[];
extern void AudioGroupBankRequester_constructRequests();
extern void __construct_array(void* array, void (*ctor)(void*), void (*dtor)(void*), int size, int count);
void AudioGroupBankRequester_groupBankLoader() { __construct_array(lbl_1_bss_4CA0, (void (*)(void*))AudioGroupBankRequester_constructRequests, 0, 0x10, 0x30); }
#pragma force_active on
__declspec(section ".ctors") extern void* const ctor_1_1F008C = (void*)AudioGroupBankRequester_groupBankLoader;
#pragma force_active reset
}
