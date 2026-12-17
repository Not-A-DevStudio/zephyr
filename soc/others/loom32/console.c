/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT loom_csr_uart

#include <zephyr/drivers/uart.h>

static int loom_poll_in(const struct device *dev, unsigned char *byte)
{
	/* LoomRtosTop has no receive path. */
	return -1;
}

static void loom_poll_out(const struct device *dev, unsigned char byte)
{
	__asm__ volatile ("csrw 0x7d2, %0" : : "r" (byte));
}

static DEVICE_API(uart, loom_uart_api) = {
	.poll_in = loom_poll_in,
	.poll_out = loom_poll_out,
};

DEVICE_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, PRE_KERNEL_1,
		      CONFIG_SERIAL_INIT_PRIORITY, &loom_uart_api);
