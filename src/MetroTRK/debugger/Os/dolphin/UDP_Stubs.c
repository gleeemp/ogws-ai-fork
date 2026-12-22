#include <types.h>
#include <macros.h>

DECL_WEAK int udp_cc_initialize(void) {
    return -1;
}

DECL_WEAK int udp_cc_shutdown(void) {
    return -1;
}

DECL_WEAK int udp_cc_open(void) {
    return -1;
}

DECL_WEAK int udp_cc_close(void) {
    return -1;
}

DECL_WEAK int udp_cc_read(void) {
    return 0;
}

DECL_WEAK int udp_cc_write(void) {
    return 0;
}

DECL_WEAK int udp_cc_peek(void) {
    return 0;
}

DECL_WEAK int udp_cc_pre_continue(void) {
    return -1;
}

DECL_WEAK int udp_cc_post_stop(void) {
    return -1;
}
