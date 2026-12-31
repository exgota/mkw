extern "C" {
void* some_dt(void* s, int f) { if (s != 0 && f > 0) ::operator delete(s); return s; }
}
