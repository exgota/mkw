#include "nw4r/lyt/lyt_arcResourceAccessor.h"

struct FontRefLinkMirror {
    void* next;
    void* prev;
    char name[FONTNAMEBUF_MAX];
    void* font;
};

extern "C" void FontRefLink_construct(FontRefLinkMirror* self) {
    self->next = 0;
    self->prev = 0;
    self->font = 0;
}

void nw4r::lyt::FontRefLink::Set(const char* name, nw4r::ut::Font* font) {
    strcpy(mFontName, name);
    mFont = font;
}
