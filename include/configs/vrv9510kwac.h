/*
 * Copyright (C) 2013 Luka Perkov <luka@openwrt.org>
 * Copyright (C) 2012-2015 Daniel Schwierzeck, <daniel.schwierzeck@gmail.com>
 * Copyright (C) 2022-2023 Daniel Huici, <danielhuici@hotmail.com>
 * 
 * SPDX-License-Identifier:	GPL-2.0+
 */

#ifndef __CONFIG_H
#define __CONFIG_H

#define CONFIG_IDENT_STRING	"VRV9510KWAC"
#define CONFIG_BOARD_NAME	"Arcadyan VRV9510KWAC"

/* Configure SoC */
#define CONFIG_LTQ_SUPPORT_UART		/* Enable ASC and UART */

#define CONFIG_LTQ_SUPPORT_ETHERNET	/* Enable ethernet */
#define CONFIG_FW_VRX200_PHY11G_A1X

#define CONFIG_LTQ_SUPPORT_NAND_FLASH		/* Have a ZENTEL A5U1GA31ATS 8G NAND flash */
#define CONFIG_SYS_NAND_USE_FLASH_BBT

#define CONFIG_LTQ_SUPPORT_SPL_NAND_FLASH	/* Build NAND flash SPL */
#define CONFIG_LTQ_NAND_CS1
#define CONFIG_SYS_NAND_PAGE_COUNT	64
#define CONFIG_SYS_NAND_PAGE_SIZE	2048
#define CONFIG_SYS_NAND_OOBSIZE		64
#define CONFIG_SYS_NAND_BLOCK_SIZE	(128 * 1024) /* 128 KB */
#define CONFIG_SYS_NAND_5_ADDR_CYCLE
#define CONFIG_SYS_BOOTM_LEN          (64 * 1024 * 1024)       /* 64 MB */

#define CONFIG_LTQ_SPL_COMP_LZO
#define CONFIG_LTQ_SPL_CONSOLE
#define CONFIG_LTQ_SPL_MC_TUNE
#define CONFIG_MISC_INIT_R

/* MTD devices */
#define CONFIG_MTD_DEVICE
#define CONFIG_MTD_PARTITIONS
#define CONFIG_CMD_MTD
#define CONFIG_CMD_MTDPARTS
#define CONFIG_CMD_UBI
#define CONFIG_RBTREE

/* Pull in default board configs for Lantiq XWAY VRX200 */
#include <asm/lantiq/config.h>
#include <asm/arch/config.h>

/* Environment */
#if defined(CONFIG_SYS_BOOT_NANDSPL)
#define CONFIG_SPL_TPL_OFFS		0x800
#define CONFIG_SPL_TPL_SIZE		0x5000
#define CONFIG_SPL_MC_TUNE_OFFS		0x5800
#define CONFIG_SPL_U_BOOT_OFFS		0x20000
#define CONFIG_SPL_U_BOOT_SIZE		0x60000
#define CONFIG_ENV_IS_IN_NAND
#define CONFIG_ENV_OFFSET		0x6f00000
#define CONFIG_ENV_OFFSET_REDUND	0x7000000
#define CONFIG_ENV_SECT_SIZE		0x100000
#define MTDIDS_DEFAULT			"nand0=ifx_nand"
#define MTDPARTS_DEFAULT		\
	"mtdparts=ifx_nand:1m(uboot),7m(kernel),48m(rootfs),7m(kernel2),48m(rootfs2),1m(ubootcfg),1m(bakubootcfg),1m(pricfg),1m(seccfg),10m(pri_rw_fs),1m(manuf),-(BBT)"
#else
#define CONFIG_ENV_IS_NOWHERE
#define CONFIG_EXTRA_ENV_SETTINGS		\
	"f_BBT_addr=0x07E00000\0"		\
	"f_BBT_end=0x07FFFFFF\0"		\
	"f_BBT_size=0x00200000\0"		\
	"f_bakubootcfg_addr=0x07000000\0"		\
	"f_bakubootcfg_end=0x070FFFFF\0"		\
	"f_bakubootcfg_size=0x00020000\0"		\
	"f_ddrconfig_addr=0x00003FE8\0"		\
	"f_ddrconfig_size=24\0"		\
	"f_kernel2_addr=0x03800000\0"		\
	"f_kernel2_end=0x03EFFFFF\0"		\
	"f_kernel2_size=0x00700000\0"		\
	"f_kernel_addr=0x00100000\0"		\
	"f_kernel_end=0x007FFFFF\0"		\
	"f_kernel_size=0x00700000\0"		\
	"f_manuf_addr=0x07D00000\0"		\
	"f_manuf_end=0x07DFFFFF\0"		\
	"f_manuf_size=0x00020000\0"		\
	"f_pri_rw_fs_addr=0x07300000\0"		\
	"f_pri_rw_fs_end=0x07CFFFFF\0"		\
	"f_pri_rw_fs_size=0x00A00000\0"		\
	"f_pricfg_addr=0x07100000\0"		\
	"f_pricfg_end=0x071FFFFF\0"		\
	"f_pricfg_size=0x00080000\0"		\
	"f_rootfs2_addr=0x03F00000\0"		\
	"f_rootfs2_end=0x06EFFFFF\0"		\
	"f_rootfs2_size=0x03000000\0"		\
	"f_rootfs_addr=0x00800000\0"		\
	"f_rootfs_end=0x037FFFFF\0"		\
	"f_rootfs_size=0x03000000\0"		\
	"f_seccfg_addr=0x07200000\0"		\
	"f_seccfg_end=0x072FFFFF\0"		\
	"f_seccfg_size=0x00080000\0"		\
	"f_uboot_addr=0x00000000\0"		\
	"f_uboot_end=0x000FFFFF\0"		\
	"f_uboot_size=0x00080000\0"		\
	"f_ubootcfg_addr=0x06F00000\0"		\
	"f_ubootcfg_end=0x06FFFFFF\0"		\
	"f_ubootcfg_size=0x00020000\0"		\
	"backup_all=run backup_manuf backup_ubootcfg backup_bakubootcfg backup_pricfg backup_seccfg backup_kernel backup_rootfs backup_pri_rw_fs backup_uboot backup_kernel2 backup_rootfs2 backup_BBT\0"		\
	"backup_uboot=nand read $(loadaddr) $(f_uboot_addr) $(f_uboot_size);tftpput $(loadaddr) $(f_uboot_size) $(tftppath)uboot\0"		\
	"backup_kernel=nand read $(loadaddr) $(f_kernel_addr) $(f_kernel_size);tftpput $(loadaddr) $(f_kernel_size) $(tftppath)kernel\0"		\
	"backup_rootfs=nand read $(loadaddr) $(f_rootfs_addr) $(f_rootfs_size);tftpput $(loadaddr) $(f_rootfs_size) $(tftppath)rootfs\0"		\
	"backup_kernel=nand read $(loadaddr) $(f_kernel2_addr) $(f_kernel2_size);tftpput $(loadaddr) $(f_kernel2_size) $(tftppath)kernel2\0"		\
	"backup_rootfs2=nand read $(loadaddr) $(f_rootfs2_addr) $(f_rootfs2_size);tftpput $(loadaddr) $(f_rootfs2_size) $(tftppath)rootfs2\0"		\
	"backup_ubootcfg=nand read $(loadaddr) $(f_ubootcfg_addr) $(f_ubootcfg_size);tftpput $(loadaddr) $(f_ubootcfg_size) $(tftppath)ubootcfg\0"		\
	"backup_bakubootcfg=nand read $(loadaddr) $(f_bakubootcfg_addr) $(f_bakubootcfg_size);tftpput $(loadaddr) $(f_bakubootcfg_size) $(tftppath)bakubootcfg\0"		\
	"backup_pricfg=nand read $(loadaddr) $(f_pricfg_addr) $(f_pricfg_size);tftpput $(loadaddr) $(f_pricfg_size) $(tftppath)pricfg\0"		\
	"backup_seccfg=nand read $(loadaddr) $(f_seccfg_addr) $(f_seccfg_size);tftpput $(loadaddr) $(f_seccfg_size) $(tftppath)seccfg\0"		\
	"backup_pri_rw_fs=nand read $(loadaddr) $(f_pri_rw_fs_addr) $(f_pri_rw_fs_size);tftpput $(loadaddr) $(f_pri_rw_fs_size) $(tftppath)pri_rw_fs\0"		\
	"backup_manuf=nand read $(loadaddr) $(f_manuf_addr) $(f_manuf_size);tftpput $(loadaddr) $(f_manuf_size) $(tftppath)manuf\0"		\
	"backup_BBT=nand read $(loadaddr) $(f_BBT_addr) $(f_BBT_size);tftpput $(loadaddr) $(f_BBT_size) $(tftppath)BBT\0"		\
  "u-boot=sys_uboot.bin\0"		\
	"update_uboot=tftpboot $(loadaddr) $(tftppath)$(u-boot);"		\
	"nand erase $(f_uboot_addr) $(filesize);"		\
	"nand write $(loadaddr) $(f_uboot_addr) $(filesize)\0"
	/* CONFIG_ENV_LANTIQ_DEFAULTS */

#define MTDPARTS_DEFAULT		"mtdparts="
#endif
#define CONFIG_ENV_SIZE			0x20000
#define CONFIG_ENV_SIZE_REDUND			(CONFIG_ENV_SIZE)

/* Console */
#define CONFIG_LTQ_ADVANCED_CONSOLE
#define CONFIG_BAUDRATE			115200
#define CONFIG_CONSOLE_ASC		1
#define CONFIG_BOOTDELAY		3

/* Commands */
#define CONFIG_CMD_PING
#define CONFIG_CMD_MISC
#define CONFIG_CMD_ECHO
#define CONFIG_CMD_TFTPPUT

/* Boot */
#define CONFIG_MIPS_BOOT_FDT
#define CONFIG_FIT
#define CONFIG_OF_LIBFDT
#define CONFIG_LZMA
#define CONFIG_LZO
#define CONFIG_BOARD_LATE_INIT

/* Environment */
#define CONFIG_LOADADDR			CONFIG_SYS_LOAD_ADDR

/* Ethernet */
#if defined(CONFIG_LTQ_SUPPORT_ETHERNET)
#define CONFIG_ETHADDR		00:01:02:03:04:05
#define CONFIG_SERVERIP		192.168.2.100
#define CONFIG_IPADDR		192.168.2.1
#endif

#endif /* __CONFIG_H */
