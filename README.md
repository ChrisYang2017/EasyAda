# list the supported platforms
	`make defconfig`

# make the defconfig
replace ${plat} with the one you choose.
	`make plat_${plat}_defconfig`

# build the kernel
	`make kernel`

