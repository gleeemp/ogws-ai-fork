#ifndef MSL_ANSI_FILES_H
#define MSL_ANSI_FILES_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef u32 __file_handle;

typedef struct {
    u32 open_file : 2;        // at 0x0
    u32 io_mode : 3;          // at 0x0
    u32 buffer_mode : 2;      // at 0x0
    u32 file_kind : 3;        // at 0x0
    u32 file_orientation : 2; // at 0x0
    u32 binary_io : 1;        // at 0x0
} __file_modes;

typedef enum {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file,
} __file_kind;

typedef enum {
    __unoriented,
    __char_oriented,
    __wide_oriented,
} __file_orientation;

typedef struct {
    u32 io_state : 3;   // at 0x0
    u32 free_buffer : 1;// at 0x0
    u32 : 4;            // at 0x0
    u8 eof;             // at 0x1
    u8 error;           // at 0x2
} __file_state;

typedef enum {
    __neutral,
    __writing,
    __reading,
    __rereading,
} __io_states;

typedef int (*__pos_proc)(__file_handle file, long* position, int mode, void* ref_con);
typedef int (*__io_proc)(__file_handle file, u8* buff, u32* count, void* ref_con);
typedef int (*__close_proc)(__file_handle file);

typedef struct FILE {
    __file_handle handle;               // at 0x0
    __file_modes mode;                  // at 0x4
    __file_state state;                 // at 0x8
    u8 is_dynamically_allocated;        // at 0xC
    u8 char_buffer;                     // at 0xD
    u8 char_buffer_overflow;            // at 0xE
    u8 ungetc_buffer[2];                // at 0xF
    u16 ungetwc_buffer[2];              // at 0x12
    u32 position;                       // at 0x18
    u8* buffer;                         // at 0x1C
    u32 buffer_size;                    // at 0x20
    u8* buffer_ptr;                     // at 0x24
    u32 buffer_len;                     // at 0x28
    u32 buffer_alignment;               // at 0x2C
    u32 saved_buffer_len;               // at 0x30
    u32 buffer_pos;                     // at 0x34
    __pos_proc position_proc;           // at 0x38
    __io_proc read_proc;                // at 0x3C
    __io_proc write_proc;               // at 0x40
    __close_proc close_proc;            // at 0x44
    void* ref_con;                      // at 0x48
    struct FILE* next_file_struct;      // at 0x4C
} FILE;

extern FILE __files[];

void __prep_buffer(FILE* file);
int __flush_buffer(FILE* file, u32* bytes_flushed);
int __flush_all(void);
void __close_all(void);

int __read_console(__file_handle file, u8* buffer, u32* count, void* ref_con);
int __write_console(__file_handle file, u8* buffer, u32* count, void* ref_con);
int __close_console(__file_handle file);

extern void (*__stdio_exit)(void);

#ifdef __cplusplus
}
#endif
#endif
