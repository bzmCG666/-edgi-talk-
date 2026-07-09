/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Alert Manager — confidence >= 80% → danger alert
 */

#ifndef __ALERT_MANAGER_H__
#define __ALERT_MANAGER_H__

#include <rtthread.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ALERT_THRESHOLD  0.70f   /* 警报阈值 */

int  alert_manager_init(void);
int  alert_danger(float confidence, float temp, float humi);
void alert_stop(void);
void alert_set_cooldown_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif
