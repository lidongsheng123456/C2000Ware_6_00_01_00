//###########################################################################
//
// FILE:   cpu1brom_escape_point_table.h
//
// TITLE:  Contains escape point table
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BROM_ESCAPE_POINT_H
#define BROM_ESCAPE_POINT_H

//
// Hardware Assisted Table
//
#define CPU1BROM_HW_PATCH_TABLE_START           0x7156AUL
#define CPU1BROM_HW_NUMBER_OF_PATCHES           0x10U // 16
#define CPU1BROM_HW_PATCH_TABLE_DATA_OFFSET     0x2UL
#define CPU1BROM_HW_PATCH_TABLE_NEXT_ENTRY      0x4UL
#define CPU1BROM_HW_PATCH_REG_NEXT_ENTRY        0x2U
#define CPU1BROM_HW_PATCH_SKIP_CONFIG           0xFFFFFFFFUL

#define TI_OTP_HW_PATCH_TABLE_KEY               (HWREG(0x71568UL))
#define HW_PATCH_TABLE_KEY                      0x5A5A5A5AUL

//
// Escape Point Table
//

#define TI_OTP_SW_PATCH_POINT_KEY               (HWREG(0x715B0UL))
#define SW_PATCH_POINT_KEY                      0x5A5A5A5AUL

#define OTP_BOOT_ESCAPE_TABLE_START             0x715B2UL
#define CPU1BROM_TI_OTP_ESCAPE_POINT_1          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+0U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_2          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+1U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_3          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+2U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_4          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+3U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_5          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+4U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_6          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+5U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_7          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+6U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_8          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+7U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_9          (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+8U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_10         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+9U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_11         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+10U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_12         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+11U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_13         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+12U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_14         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+13U))
#define CPU1BROM_TI_OTP_ESCAPE_POINT_15         (HWREGH((OTP_BOOT_ESCAPE_TABLE_START)+14U))


#define EXECUTE_ESCAPE_POINT(PATCH_OFFSET)      ((void (*)(void))(0x71000UL + (uint32_t)PATCH_OFFSET))()

extern uint32_t swPatchKey;

#endif // BROM_ESCAPE_POINT_H
