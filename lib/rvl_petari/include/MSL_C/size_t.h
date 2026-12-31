#pragma once

#if defined(__MWERKS__) || defined(CONSOLE_PORT)
typedef unsigned long size_t;
#else
typedef unsigned int size_t;
#endif
