/*
 * Edgi_Talk_M55_WIFISafety — Driver Fatigue Monitor
 *
 * Camera AI closed-eye detection + audio alert + SD card danger log.
 * KEY P8.3 toggles UVC on/off.  Red flash overlay on LCD when danger detected.
 */

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <dirent.h>
#include <sys/stat.h>
#include <finsh.h>
#include <msh.h>
#include <stdlib.h>
#include <malloc.h>
#include <errno.h>
#include "usbh_core.h"
#include "alert_manager.h"
#include "aht10.h"

int posix_memalign(void **memptr, size_t alignment, size_t size)
{
    void *ptr = memalign(alignment, size);
    if (ptr == RT_NULL) return ENOMEM;
    *memptr = ptr;
    return 0;
}

#define LED_PIN_G       GET_PIN(16, 6)
#define KEY_PIN         GET_PIN(8, 3)

static volatile int g_uvc_toggle_req = 0;

/* AHT20 sensor: global temp/humidity for alert log */
float g_aht_temp = 0.0f;
float g_aht_humi = 0.0f;
static aht10_device_t aht10_dev = RT_NULL;

static void aht20_read_thread(void *parameter)
{
    (void)parameter;
    while (1) {
        if (aht10_dev != RT_NULL) {
            g_aht_temp = aht10_read_temperature(aht10_dev);
            g_aht_humi = aht10_read_humidity(aht10_dev);
        }
        rt_thread_mdelay(2000);
    }
}

static void key_uvc_isr(void *args)
{
    (void)args;
    g_uvc_toggle_req = 1;
}

#ifdef RT_USING_DFS
static int cmd_sdlist(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "/sdcard";
    DIR *dir; struct dirent *entry; struct stat st;
    char full[256]; int files = 0; uint32_t total = 0;

    dir = opendir(path);
    if (dir == RT_NULL) {
        rt_kprintf("sdlist: '%s' not mounted or not exist\n", path);
        return -1;
    }
    rt_kprintf("\n  %s\n  %-8s %-10s %s\n  -------- ---------- --------------------------------\n",
               path, "Size", "Type", "Name");
    while ((entry = readdir(dir)) != RT_NULL) {
        rt_snprintf(full, sizeof(full), "%s/%s", path, entry->d_name);
        if (stat(full, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) continue;
        char sz[16];
        if (st.st_size < 1024) rt_snprintf(sz, sizeof(sz), "%uB", (unsigned)st.st_size);
        else if (st.st_size < 1048576) rt_snprintf(sz, sizeof(sz), "%.1fK", st.st_size/1024.0f);
        else rt_snprintf(sz, sizeof(sz), "%.1fM", st.st_size/1048576.0f);
        rt_kprintf("  %-8s %-10s %s\n", sz, "FILE", entry->d_name);
        files++; total += (uint32_t)st.st_size;
    }
    closedir(dir);
    rt_kprintf("  -------- ---------- --------------------------------\n");
    rt_kprintf("  %d file(s), %u bytes total\n\n", files, (unsigned)total);
    return 0;
}
MSH_CMD_EXPORT_ALIAS(cmd_sdlist, sdlist, sdlist [path] - list SD card files);
#endif

int main(void)
{
    rt_kprintf("Hello RT-Thread\n");
    rt_kprintf("Driver Safety Monitor - CM55\n");

    usbh_initialize(0, USBHS_BASE, NULL);
    alert_manager_init();

    /* AHT20 sensor on i2c1 (SCL=P10.5, SDA=P10.4) */
    aht10_dev = aht10_init(PKG_AHT10_I2C_BUS_NAME);
    if (aht10_dev == RT_NULL) {
        rt_kprintf("AHT20 sensor init failed\n");
    } else {
        rt_thread_t t = rt_thread_create("aht20", aht20_read_thread, RT_NULL,
                                         1536, 15, 20);
        if (t) rt_thread_startup(t);
        rt_kprintf("AHT20 sensor OK\n");
    }

    rt_pin_mode(LED_PIN_G, PIN_MODE_OUTPUT);
    rt_pin_mode(KEY_PIN, PIN_MODE_INPUT_PULLUP);
    rt_pin_attach_irq(KEY_PIN, PIN_IRQ_MODE_FALLING, key_uvc_isr, RT_NULL);
    rt_pin_irq_enable(KEY_PIN, PIN_IRQ_ENABLE);

    rt_kprintf("  KEY(P8.3) = toggle AI  |  sdlist = SD files\n");

    while (1) {
        if (g_uvc_toggle_req) {
            g_uvc_toggle_req = 0;
            if (rt_thread_find("uvc_fps") != RT_NULL) {
                rt_kprintf("[KEY] Stop detection\n");
                msh_exec("usbh_uvc_stop", rt_strlen("usbh_uvc_stop"));
            } else {
                rt_kprintf("[KEY] Start detection\n");
                msh_exec("usbh_uvc_start 0 320 240",
                         rt_strlen("usbh_uvc_start 0 320 240"));
            }
        }
        rt_pin_write(LED_PIN_G, PIN_LOW);
        rt_thread_mdelay(500);
        rt_pin_write(LED_PIN_G, PIN_HIGH);
        rt_thread_mdelay(500);
    }
    return 0;
}
