// SPDX-License-Identifier: GPL-2.0+
/*
 * Allwinner B288 (sun8iw10p1) CCU gates and resets
 */

#include <clk-uclass.h>
#include <dm.h>
#include <errno.h>
#include <clk/sunxi.h>
#include <dt-bindings/clock/sun8i-b288-ccu.h>
#include <dt-bindings/reset/sun8i-b288-ccu.h>
#include <linux/bitops.h>

static const struct ccu_clk_gate b288_gates[] = {
	[CLK_BUS_DMA]		= GATE(0x060, BIT(6)),
	[CLK_BUS_SDMMC0_BUS]	= GATE(0x060, BIT(8)),
	[CLK_BUS_SDMMC1_BUS]	= GATE(0x060, BIT(9)),
	[CLK_BUS_SDMMC2_BUS]	= GATE(0x060, BIT(10)),
	[CLK_BUS_SDMMC3_BUS]	= GATE(0x060, BIT(11)),
	[CLK_BUS_NAND]		= GATE(0x060, BIT(13)),
	[CLK_BUS_SDRAM]		= GATE(0x060, BIT(14)),
	[CLK_BUS_PSRAM]		= GATE(0x060, BIT(15)),
	[CLK_BUS_SPI0]		= GATE(0x060, BIT(20)),
	[CLK_BUS_SPI1]		= GATE(0x060, BIT(21)),
	[CLK_BUS_SPI2]		= GATE(0x060, BIT(22)),
	[CLK_BUS_USBOTG]	= GATE(0x060, BIT(24)),
	[CLK_BUS_USBEHCI0]	= GATE(0x060, BIT(26)),
	[CLK_BUS_USBOHCI0]	= GATE(0x060, BIT(29)),
	[CLK_BUS_TCON0]		= GATE(0x064, BIT(4)),
	[CLK_BUS_CSI]		= GATE(0x064, BIT(8)),
	[CLK_BUS_DE]		= GATE(0x064, BIT(12)),
	[CLK_BUS_EE]		= GATE(0x064, BIT(13)),
	[CLK_BUS_ADDA]		= GATE(0x068, BIT(0)),
	[CLK_BUS_SPDIF]		= GATE(0x068, BIT(1)),
	[CLK_BUS_DSD]		= GATE(0x068, BIT(2)),
	[CLK_BUS_DMIC]		= GATE(0x068, BIT(3)),
	[CLK_BUS_PIO]		= GATE(0x068, BIT(5)),
	[CLK_BUS_THS]		= GATE(0x068, BIT(8)),
	[CLK_BUS_KEYADC]	= GATE(0x068, BIT(9)),
	[CLK_BUS_GPADC]		= GATE(0x068, BIT(10)),
	[CLK_BUS_I2S0]		= GATE(0x068, BIT(12)),
	[CLK_BUS_I2S1]		= GATE(0x068, BIT(13)),
	[CLK_BUS_TWI0]		= GATE(0x06c, BIT(0)),
	[CLK_BUS_TWI1]		= GATE(0x06c, BIT(1)),
	[CLK_BUS_TWI2]		= GATE(0x06c, BIT(2)),
	[CLK_BUS_UART0]		= GATE(0x06c, BIT(16)),
	[CLK_BUS_UART1]		= GATE(0x06c, BIT(17)),
	[CLK_BUS_UART2]		= GATE(0x06c, BIT(18)),
	[CLK_BUS_UART3]		= GATE(0x06c, BIT(19)),
	[CLK_BUS_UART4]		= GATE(0x06c, BIT(20)),
	[CLK_BUS_UART5]		= GATE(0x06c, BIT(21)),
};

static const struct ccu_reset b288_resets[] = {
	[RST_USBPHY0]		= RESET(0x0cc, BIT(0)),
	[RST_MBUS]		= RESET(0x0fc, BIT(31)),
	[RST_BUS_DMA]		= RESET(0x2c0, BIT(6)),
	[RST_BUS_MMC0]		= RESET(0x2c0, BIT(8)),
	[RST_BUS_MMC1]		= RESET(0x2c0, BIT(9)),
	[RST_BUS_MMC2]		= RESET(0x2c0, BIT(10)),
	[RST_BUS_MMC3]		= RESET(0x2c0, BIT(11)),
	[RST_BUS_NAND]		= RESET(0x2c0, BIT(13)),
	[RST_BUS_DRAM]		= RESET(0x2c0, BIT(14)),
	[RST_BUS_PSRAM]		= RESET(0x2c0, BIT(15)),
	[RST_BUS_SPI0]		= RESET(0x2c0, BIT(20)),
	[RST_BUS_SPI1]		= RESET(0x2c0, BIT(21)),
	[RST_BUS_SPI2]		= RESET(0x2c0, BIT(22)),
	[RST_BUS_OTG]		= RESET(0x2c0, BIT(24)),
	[RST_BUS_EHCI0]		= RESET(0x2c0, BIT(26)),
	[RST_BUS_OHCI0]		= RESET(0x2c0, BIT(29)),
	[RST_BUS_WLAN]		= RESET(0x2c4, BIT(1)),
	[RST_BUS_TCON0]		= RESET(0x2c4, BIT(4)),
	[RST_BUS_CSI]		= RESET(0x2c4, BIT(8)),
	[RST_BUS_DE]		= RESET(0x2c4, BIT(12)),
	[RST_BUS_EE]		= RESET(0x2c4, BIT(13)),
	[RST_BUS_ADDA]		= RESET(0x2d0, BIT(0)),
	[RST_BUS_SPDIF]		= RESET(0x2d0, BIT(1)),
	[RST_BUS_DSD]		= RESET(0x2d0, BIT(2)),
	[RST_BUS_DMIC]		= RESET(0x2d0, BIT(3)),
	[RST_BUS_THS]		= RESET(0x2d0, BIT(8)),
	[RST_BUS_KEYADC]	= RESET(0x2d0, BIT(9)),
	[RST_BUS_GPADC]		= RESET(0x2d0, BIT(10)),
	[RST_BUS_I2S0]		= RESET(0x2d0, BIT(12)),
	[RST_BUS_I2S1]		= RESET(0x2d0, BIT(13)),
	[RST_BUS_I2C0]		= RESET(0x2d8, BIT(0)),
	[RST_BUS_I2C1]		= RESET(0x2d8, BIT(1)),
	[RST_BUS_I2C2]		= RESET(0x2d8, BIT(2)),
	[RST_BUS_UART0]		= RESET(0x2d8, BIT(16)),
	[RST_BUS_UART1]		= RESET(0x2d8, BIT(17)),
	[RST_BUS_UART2]		= RESET(0x2d8, BIT(18)),
	[RST_BUS_UART3]		= RESET(0x2d8, BIT(19)),
	[RST_BUS_UART4]		= RESET(0x2d8, BIT(20)),
	[RST_BUS_UART5]		= RESET(0x2d8, BIT(21)),
};

const struct ccu_desc b288_ccu_desc = {
	.gates = b288_gates,
	.resets = b288_resets,
	.num_gates = ARRAY_SIZE(b288_gates),
	.num_resets = ARRAY_SIZE(b288_resets),
};
