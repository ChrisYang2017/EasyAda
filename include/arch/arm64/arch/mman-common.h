#ifndef ASM_GENERIC_MMAN_COMMON_H
#define ASM_GENERIC_MMAN_COMMON_H

#define PROT_NONE 0x0U
#define PROT_READ 0x1U
#define PROT_WRITE 0x2U
#define PROT_EXEC 0x4U

#define MAP_TYPE 0x0f

#define MAP_SHARED 0x10U
#define MAP_PRIVATE 0x20U
#define MAP_FIXED 0x40U

#define MAP_GLOBAL 0x80U

#define MAP_FAILED (0)

#endif