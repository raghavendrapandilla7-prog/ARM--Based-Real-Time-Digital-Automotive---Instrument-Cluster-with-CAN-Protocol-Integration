#include "cluster.h"

u32 adc_to_speed(u32 raw)
{
    return raw * SPEED_MAX_KMH / 1023u;
}

/* LM35: 10 mV per degree C with a 3.3 V ADC reference. */
u32 adc_to_temp(u32 raw)
{
    return raw * 330u / 1023u;
}

static void set_lamp(u8 *lamp, u32 value, u32 on, u32 off)
{
    if (value == on) {
        *lamp = 1;
    } else if (value == off) {
        *lamp = 0;
    }
}

void cluster_on_frame(cluster_t *c, const CAN2 *f, u32 now)
{
    u32 command = f->byteA & 0xFFu;
    u32 raw = f->byteA & 0xFFFFu;

    if (f->rtr || f->dlc < 1u) {
        return;
    }
    switch (f->id) {
    case ID_HEADLIGHT:
        set_lamp(&c->headlight, command, HEADLIGHT_ON, HEADLIGHT_OFF);
        break;
    case ID_LEFT:
        set_lamp(&c->left, command, LEFT_ON, LEFT_OFF);
        break;
    case ID_RIGHT:
        set_lamp(&c->right, command, RIGHT_ON, RIGHT_OFF);
        break;
    case ID_SPEED:
        if (f->dlc >= 2u && raw <= 1023u) {
            c->speed_kmh = adc_to_speed(raw);
            c->speed_time = now;
            c->speed_seen = 1;
        }
        break;
    case ID_TEMP:
        if (f->dlc >= 2u && raw <= 1023u) {
            c->temp_c = adc_to_temp(raw);
            c->temp_time = now;
            c->temp_seen = 1;
        }
        break;
    default:
        break;
    }
}

lamps_t cluster_lamps(const cluster_t *c, u32 now)
{
    u8 phase = (u8)((now / BLINK_MS) % 2u == 0u);
    lamps_t lamps;

    lamps.headlight = c->headlight;
    lamps.left = c->left && phase;
    lamps.right = c->right && phase;
    return lamps;
}

static void put_text(char *dst, const char *text)
{
    while (*text) {
        *dst++ = *text++;
    }
}

/* Three characters, right aligned; "---" when the value is not current. */
static void put_value(char *dst, u32 value, int valid)
{
    int i;

    if (!valid) {
        put_text(dst, "---");
        return;
    }
    for (i = 2; i >= 0; i--) {
        dst[i] = (value || i == 2) ? (char)('0' + value % 10u) : ' ';
        value /= 10u;
    }
}

void cluster_render(const cluster_t *c, u32 now, char *line1, char *line2)
{
    lamps_t lamps = cluster_lamps(c, now);
    int speed_ok = c->speed_seen && now - c->speed_time <= STALE_MS;
    int temp_ok = c->temp_seen && now - c->temp_time <= STALE_MS;
    u32 i;

    for (i = 0; i < LCD_COLS; i++) {
        line1[i] = ' ';
        line2[i] = ' ';
    }
    line1[LCD_COLS] = '\0';
    line2[LCD_COLS] = '\0';

    put_text(line1, "SPD ");
    put_value(line1 + 4, c->speed_kmh, speed_ok);
    put_text(line1 + 7, "km/h");
    put_text(line2, "TMP ");
    put_value(line2 + 4, c->temp_c, temp_ok);
    line2[7] = 'C';
    if (temp_ok && c->temp_c >= TEMP_WARN_C) {
        put_text(line2 + 9, "HOT");
    }
    line1[14] = lamps.headlight ? 'H' : ' ';
    line2[13] = lamps.left ? '<' : ' ';
    line2[15] = lamps.right ? '>' : ' ';
}
