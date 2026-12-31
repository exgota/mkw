typedef unsigned char u8;

extern "C" void TextUpDownValueControl_setColor_BaseColours_80641028(void*);
extern "C" void TextUpDownValueControl_setBorderColours_80640F74(void*);
extern "C" void TextUpDownValueControl_get3rdAnimStartFrame_80640F00(void*);
extern "C" void TextUpDownValueControl_isOKStop(void*);
extern "C" void TextUpDownValueControl_onClick_80640DFC(void*);
extern "C" void TextUpDownValueControl_setMessageAnimated_80640D0C(void*);
extern "C" void fn_1_130928(void*);
extern "C" void TextUpDownValueControl_onSelect_80640B68(void*);
extern "C" void TextUpDownValueControl_initText_80640AA0(void*);
extern "C" void TextUpDownValueControl_getTextControl_80642988(void*);

extern "C" void TextUpDownValueControl_setColor_BaseColours_80642A50(u8* self) { TextUpDownValueControl_setColor_BaseColours_80641028(self - 0x174); }
extern "C" void TextUpDownValueControl_setBorderColours_80642A58(u8* self) { TextUpDownValueControl_setBorderColours_80640F74(self - 0x174); }
extern "C" void TextUpDownValueControl_get3rdAnimStartFrame_80642A60(u8* self) { TextUpDownValueControl_get3rdAnimStartFrame_80640F00(self - 0x174); }
extern "C" void TextUpDownValueControl_animate(u8* self) { TextUpDownValueControl_isOKStop(self - 0x174); }
extern "C" void TextUpDownValueControl_onClick_80642A70(u8* self) { TextUpDownValueControl_onClick_80640DFC(self - 0x174); }
extern "C" void TextUpDownValueControl_setMessageAnimated_80642A78(u8* self) { TextUpDownValueControl_setMessageAnimated_80640D0C(self - 0x174); }
extern "C" void TextUpDownValueControl_setMessage(u8* self) { fn_1_130928(self - 0x174); }
extern "C" void TextUpDownValueControl_onSelect_80642A88(u8* self) { TextUpDownValueControl_onSelect_80640B68(self - 0x174); }
extern "C" void TextUpDownValueControl_initText_80642A90(u8* self) { TextUpDownValueControl_initText_80640AA0(self - 0x174); }
extern "C" void TextUpDownValueControl_getTextControl_80642A98(u8* self) { TextUpDownValueControl_getTextControl_80642988(self - 0x174); }
