/*
 * am335x_evm.h
 *
 * Copyright (C) 2011 Texas Instruments Incorporated - https://www.ti.com/
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation version 2.
 *
 * This program is distributed "as is" WITHOUT ANY WARRANTY of any
 * kind, whether express or implied; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#ifndef __CONFIG_WSDA_H
#define __CONFIG_WSDA_H

#include <configs/am335x_evm.h>

#ifndef CONFIG_XPL_BUILD

#undef CFG_EXTRA_ENV_SETTINGS
#define CFG_EXTRA_ENV_SETTINGS \
	DEFAULT_LINUX_BOOT_ENV \
	"console=ttyO0,115200n8\0" \
	"bootsel=1\0" \
	"rootfstype=squashfs\0" \
	"loadbootenv=fatload mmc 1:1 ${loadaddr} uEnv.txt && env import -t ${loadaddr} ${filesize}\0" \
	"bootcmd_wsda=run wsda_boot\0" \
	"wsda_boot=run wsda_load; run wsda_bootargs; run boot_kernel\0" \
	"wsda_bootargs=setenv bootargs console=${console} ${optargs} rootwait root=${rootfs_dev} rootfstype=${rootfstype}\0" \
	"wsda_load=run wsda_load_params; if run wsda_load_squashfs; then echo Loaded WSDA kernel/fdt from squashfs; else run wsda_load_fatfs && echo Loaded WSDA kernel/fdf from boot partition; fi\0" \
	"wsda_load_params=if test $bootsel = 1; then setenv rootfs_part 2 && setenv fdt_file dTree1 && setenv uimage_file uImage1 && setenv rootfs_dev /dev/mmcblk1p2 ro; else setenv rootfs_part 3 && setenv fdt_file dTree2 && setenv uimage_file uImage2 && setenv rootfs_dev /dev/mmcblk1p3 ro; fi\0" \
	"wsda_load_squashfs=sqfsload mmc 1:${rootfs_part} ${fdtaddr} /bootfiles/device-tree.dtb && sqfsload mmc 1:${rootfs_part} ${loadaddr} /bootfiles/zImage && setenv image_type zImage\0" \
	"wsda_load_fatfs=fatload mmc 1:1 ${fdtaddr} ${fdt_file} && fatload mmc 1:1 ${loadaddr} ${uimage_file} && setenv image_type uImage\0" \
	"nfsopts=ro,nolock,v3,tcp,port=3049,mountport=3048\0" \
	"bootcmd_net=run net_boot\0" \
	"net_boot=setenv autoload no; dhcp; run net_load || run wsda_load; run net_bootargs; run boot_kernel\0" \
	"net_load=echo Loading kernel/dtb from ${serverip}:${rootpath}; tftpboot ${loadaddr} ${serverip}:zImage && tftpboot ${fdtaddr} ${serverip}:device-tree.dtb\0" \
	"net_bootargs=setenv bootargs console=${console} ${optargs} root=/dev/nfs nfsroot=${serverip}:${rootpath},${nfsopts} ip=dhcp\0" \
	"boot_kernel=echo Loading kernel with ${bootargs}; bootz ${loadaddr} - ${fdtaddr} || bootm ${loadaddr} - ${fdtaddr}\0" \
	BOOTENV \
	"boot_targets=mmc0 wsda\0" \
	"bootcmd=run loadbootenv; run distro_bootcmd\0"
#endif /* CONFIG_XPL_BUILD */

#endif	/* ! __CONFIG_WSDA_H */