/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Alert Manager — confidence >= 80% → danger alert + SD log
 */

#include <rtthread.h>
#include <stdio.h>
#include <wavplayer.h>
#include "alert_manager.h"

#define DBG_TAG              "alert"
#define DBG_LVL              DBG_INFO
#include <rtdbg.h>

#define COOLDOWN_DEFAULT_MS     3000U
#define ALERT_VOLUME            75      /* 喇叭音量 0-99，默认 55 */
#define LOG_PATH_DEFAULT    "/sdcard/danger_log.txt"
#define ALERT_WAV_PATH      "/sdcard/medium_danger_warning.wav"

static struct {
    rt_bool_t    init;
    rt_tick_t    last_tick;
    rt_tick_t    boot_tick;
    uint32_t     cooldown_ms;
    uint32_t     danger_count;
} g_ctx;

/* 写入危险驾驶记录到 SD 卡（含温湿度） */
static void alert_write_danger_log(float confidence, float temp, float humi)
{
    FILE *fp;
    uint32_t sec, h, m, s;

    fp = fopen(LOG_PATH_DEFAULT, "a");
    if (fp == NULL) { LOG_W("open danger log failed"); return; }

    sec = (uint32_t)((rt_tick_get() - g_ctx.boot_tick) / RT_TICK_PER_SECOND);
    h   = sec / 3600U;
    m   = (sec % 3600U) / 60U;
    s   = sec % 60U;

    fprintf(fp,
            "NO.%lu | Conf:%.0f%% | Temp:%.1fC | Humi:%.1f%% | "
            "Time:[%02lu:%02lu:%02lu] | "
            "Do not drive while drowsy! Please rest.\n",
            (unsigned long)g_ctx.danger_count,
            (double)(confidence * 100.0f),
            (double)temp, (double)humi,
            (unsigned long)h, (unsigned long)m, (unsigned long)s);

    fclose(fp);
}

int alert_manager_init(void)
{
    rt_memset(&g_ctx, 0, sizeof(g_ctx));
    g_ctx.boot_tick   = rt_tick_get();
    g_ctx.cooldown_ms = COOLDOWN_DEFAULT_MS;
    g_ctx.init        = RT_TRUE;

    /* 调高喇叭音量 */
    wavplayer_volume_set(ALERT_VOLUME);

    LOG_I("ready (threshold=%.0f%%, vol=%d, cooldown=%ums, wav=%s)",
          (double)(ALERT_THRESHOLD * 100.0f), ALERT_VOLUME,
          g_ctx.cooldown_ms, ALERT_WAV_PATH);
    return RT_EOK;
}

int alert_danger(float confidence, float temp, float humi)
{
    if (!g_ctx.init) return -RT_ERROR;

    rt_tick_t now = rt_tick_get();

    /* 冷却防抖 */
    if (g_ctx.cooldown_ms > 0) {
        uint32_t elapsed = ((uint32_t)(now - g_ctx.last_tick)) *
                           (1000U / RT_TICK_PER_SECOND);
        if (elapsed < g_ctx.cooldown_ms) {
            LOG_D("cooldown %u/%ums, skip", elapsed, g_ctx.cooldown_ms);
            return RT_EOK;
        }
    }

    g_ctx.danger_count++;
    g_ctx.last_tick = now;

    LOG_I("DANGER #%lu (%.0f%%, T=%.1fC H=%.1f%%) → %s",
          (unsigned long)g_ctx.danger_count,
          (double)(confidence * 100.0f),
          (double)temp, (double)humi, ALERT_WAV_PATH);

    /* 写入 SD 卡日志（含温湿度） */
    alert_write_danger_log(confidence, temp, humi);

    /* 播放警报 */
    return wavplayer_play(ALERT_WAV_PATH);
}

void alert_stop(void)
{
    if (!g_ctx.init) return;
    wavplayer_stop();
}

void alert_set_cooldown_ms(uint32_t ms) { g_ctx.cooldown_ms = ms; }
