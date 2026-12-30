/* Hardware-independent cluster state and display formatting. */
#ifndef CLUSTER_H
#define CLUSTER_H

#include "header.h"

#define LCD_COLS       16u
#define STALE_MS       500u
#define BLINK_MS       500u
#define SPEED_MAX_KMH  180u
#define TEMP_WARN_C    100u

typedef struct {
    u32 speed_kmh;
    u32 temp_c;
    u32 speed_time;
    u32 temp_time;
    u8 speed_seen;
    u8 temp_seen;
    u8 headlight;
    u8 left;
    u8 right;
} cluster_t;

typedef struct {
    u8 headlight;
    u8 left;
    u8 right;
} lamps_t;

u32 adc_to_speed(u32 raw);
u32 adc_to_temp(u32 raw);
void cluster_on_frame(cluster_t *c, const CAN2 *f, u32 now);
lamps_t cluster_lamps(const cluster_t *c, u32 now);

/* Each line buffer must hold LCD_COLS + 1 characters. */
void cluster_render(const cluster_t *c, u32 now, char *line1, char *line2);

#endif
