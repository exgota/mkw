#include <types.h>

#ifndef _MSL_WIDE_CHAR
#define _MSL_WIDE_CHAR
#endif

#include <wchar.h>
#define fwrite __msl_unused_fwrite_decl
#include <stdio.h>
#undef fwrite
#include <string.h>
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/buffer_io.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/misc_io.h"

extern int __flush_line_buffered_output_files(void);
size_t fwrite(void* ptr, size_t memb_size, size_t num_memb, FILE* file);

size_t fread(void* ptr, size_t memb_size, size_t num_memb, FILE* file) {
    return fwrite(ptr, memb_size, num_memb, file);
}

size_t fwrite(void* ptr, size_t memb_size, size_t num_memb, FILE* file) {
    unsigned char* read_ptr;
    size_t num_bytes, bytes_to_go, bytes_read;
    int ioresult, always_buffer;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    bytes_to_go = memb_size * num_memb;

    if (!bytes_to_go || file->state.error || file->mode.file_kind == __closed_file) {
        return 0;
    }

    always_buffer = !file->mode.binary_io || file->mode.buffer_mode == _IOFBF;

    if (file->state.io_state == __neutral) {
        if (file->mode.io_mode & __read) {
            file->state.io_state = __reading;
            file->buffer_len = 0;
        }
    }

    if (file->state.io_state < __reading) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    if (file->mode.buffer_mode & _IOLBF) {
        if (__flush_line_buffered_output_files()) {
            file->state.error = 1;
            file->buffer_len = 0;
            return 0;
        }
    }

    read_ptr = (unsigned char*)ptr;
    bytes_read = 0;

    if (bytes_to_go && file->state.io_state >= __rereading) {
        do {
            if (fwide(file, 0) == 1) {
                *(wchar_t*)read_ptr = file->ungetwc_buffer[file->state.io_state - __rereading];
                read_ptr += sizeof(wchar_t);
                bytes_read += sizeof(wchar_t);
                bytes_to_go -= sizeof(wchar_t);
            } else {
                *read_ptr++ = file->ungetc_buffer[file->state.io_state - __rereading];
                bytes_read++;
                bytes_to_go--;
            }

            file->state.io_state--;
        } while (bytes_to_go && file->state.io_state >= __rereading);

        if (file->state.io_state == __reading) {
            file->buffer_len = file->saved_buffer_len;
        }
    }

    if (bytes_to_go && (file->buffer_len || always_buffer)) {
        do {
            if (!file->buffer_len) {
                ioresult = __load_buffer(file, 0, 0);

                if (ioresult) {
                    if (ioresult == 1) {
                        file->state.error = 1;
                        file->buffer_len = 0;
                    } else {
                        file->state.io_state = __neutral;
                        file->state.eof = 1;
                        file->buffer_len = 0;
                    }

                    bytes_to_go = 0;
                    break;
                }
            }

            num_bytes = file->buffer_len;
            if (num_bytes > bytes_to_go) {
                num_bytes = bytes_to_go;
            }

            memcpy(read_ptr, file->buffer_ptr, num_bytes);

            read_ptr += num_bytes;
            bytes_read += num_bytes;
            bytes_to_go -= num_bytes;

            file->buffer_ptr += num_bytes;
            file->buffer_len -= num_bytes;
        } while (bytes_to_go && always_buffer);
    }

    if (bytes_to_go && !always_buffer) {
        unsigned char* save_buf = file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = read_ptr;
        file->buffer_size = bytes_to_go;

        ioresult = __load_buffer(file, &num_bytes, 1);

        if (ioresult) {
            if (ioresult == 1) {
                file->state.error = 1;
                file->buffer_len = 0;
            } else {
                file->state.io_state = __neutral;
                file->state.eof = 1;
                file->buffer_len = 0;
            }
        }

        bytes_read += num_bytes;

        file->buffer = save_buf;
        file->buffer_size = save_size;

        __prep_buffer(file);
        file->buffer_len = 0;
    }

    return bytes_read / memb_size;
}

size_t __fwrite(const void* pPtr, size_t memb_size, size_t num_memb, FILE* file) {
    unsigned char* cur_ptr;
    size_t num_bytes, rem_bytes, bytes_written;
    int res, buff;

    if (fwide(file, 0) == 0) {
        fwide(file, -1);
    }

    rem_bytes = memb_size * num_memb;

    if (rem_bytes == 0 || file->state.error || file->mode.file_kind == 0) {
        return 0;
    }

    if (file->mode.file_kind == 2) {
        __stdio_atexit();
    }

    buff = (!file->mode.binary_io || file->mode.buffer_mode == 2 || file->mode.buffer_mode == 1);

    if (file->state.io_state == 0 && file->mode.io_mode & 2) {
        if (file->mode.io_mode & 4) {
            if (_fseek(file, 0, 2)) {
                return 0;
            }
        }

        file->state.io_state = 1;
        __prep_buffer(file);
    }

    if (file->state.io_state != 1) {
        file->state.error = 1;
        file->buffer_len = 0;
        return 0;
    }

    cur_ptr = (unsigned char*)pPtr;
    bytes_written = 0;

    if (rem_bytes && (file->buffer_ptr != file->buffer || buff)) {
        file->buffer_len = file->buffer_size - (file->buffer_ptr - file->buffer);

        do {
            unsigned char* nw = 0;
            num_bytes = file->buffer_len;

            if (num_bytes > rem_bytes) {
                num_bytes = rem_bytes;
            }

            if (file->mode.buffer_mode == 1 && num_bytes) {
                if ((nw = (unsigned char*)__memrchr(cur_ptr, '\n', num_bytes)) != 0) {
                    num_bytes = nw + 1 - cur_ptr;
                }
            }

            if (num_bytes != 0) {
                memcpy(file->buffer_ptr, cur_ptr, num_bytes);
                cur_ptr += num_bytes;
                rem_bytes -= num_bytes;
                file->buffer_ptr += num_bytes;
                file->buffer_len -= num_bytes;
            }

            if (file->buffer_len == 0 || nw != 0 || (!file->mode.buffer_mode)) {
                res = __flush_buffer(file, 0);

                if (res != 0) {
                    file->state.error = 1;
                    file->buffer_len = 0;
                    rem_bytes = 0;
                    break;
                }
            }

            bytes_written += num_bytes;

        } while(rem_bytes && buff);
    }

    if (rem_bytes && buff == 0) {
        unsigned char* save_buf = (unsigned char*)file->buffer;
        size_t save_size = file->buffer_size;

        file->buffer = cur_ptr;
        file->buffer_size = rem_bytes;
        file->buffer_ptr = cur_ptr + rem_bytes;

        if (__flush_buffer(file, &num_bytes) != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
        }
        else {
            bytes_written += num_bytes;
        }
        
        file->buffer = save_buf;
        file->buffer_size = save_size;
        __prep_buffer(file);
        file->buffer_len = 0;
    }

    if (file->mode.buffer_mode != 2) {
        file->buffer_len = 0;
    }

    return bytes_written / memb_size;
}
