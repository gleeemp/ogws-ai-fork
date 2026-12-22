#ifndef HCISU_H
#define HCISU_H

#include "gki.h"
#include "bt_types.h"

/* functions of an HCI transport */
typedef struct
{
    void   (*init)(UINT8 usb_handle, UINT8 unk20, UINT16 hdr_len);
    UINT16 (*open)(UINT16* p_cfg);
    void   (*close)(void);
    UINT16 (*send)(BT_HDR* p_msg);
    UINT16 (*handle_event)(UINT16 event);
    void*  unk14;
} tHCISU_IF;

/* USB (H2) transport */
extern const tHCISU_IF hcisu_h2;

#endif
