#include "check.h"
#include "cluster.h"

static cluster_t c;
static char a[17], b[17];

static void feed(u32 id, u32 data, u8 dlc, u32 now)
{
    CAN2 f = {0};
    f.id = id;
    f.byteA = data;
    f.dlc = dlc;
    cluster_on_frame(&c, &f, now);
}

int main(void)
{
    CAN2 remote = {0};

    cluster_render(&c, 0, a, b);
    CHECK(strcmp(a, "SPD ---km/h     ") == 0);
    CHECK(strcmp(b, "TMP ---C        ") == 0);

    feed(ID_SPEED, 1023, 2, 1000);
    feed(ID_TEMP, 78, 2, 1000);
    feed(ID_HEADLIGHT, HEADLIGHT_ON, 1, 1000);
    feed(ID_LEFT, LEFT_ON, 1, 1000);
    cluster_render(&c, 1000, a, b);
    CHECK(strcmp(a, "SPD 180km/h   H ") == 0);
    CHECK(strcmp(b, "TMP  25C     <  ") == 0);

    /* Indicator off phase; values still fresh at the timeout boundary. */
    cluster_render(&c, 1500, a, b);
    CHECK(strcmp(b, "TMP  25C        ") == 0);
    cluster_render(&c, 1501, a, b);
    CHECK(strcmp(a, "SPD ---km/h   H ") == 0);

    feed(ID_TEMP, 311, 2, 2000);
    cluster_render(&c, 2500, a, b);
    CHECK(strcmp(b, "TMP 100C HOT    ") == 0);

    /* Malformed, unknown and remote frames leave the state unchanged. */
    feed(ID_SPEED, 0, 1, 2500);
    feed(ID_SPEED, 5000, 2, 2500);
    feed(ID_HEADLIGHT, 9, 1, 2500);
    feed(0x100, HEADLIGHT_OFF, 2, 2500);
    remote.id = ID_HEADLIGHT;
    remote.byteA = HEADLIGHT_OFF;
    remote.dlc = 1;
    remote.rtr = 1;
    cluster_on_frame(&c, &remote, 2500);
    CHECK(c.speed_kmh == 180 && c.headlight == 1);

    feed(ID_HEADLIGHT, HEADLIGHT_OFF, 1, 2500);
    CHECK(c.headlight == 0);

    /* Freshness survives tick counter wraparound. */
    feed(ID_SPEED, 512, 2, 0xFFFFFFF0u);
    cluster_render(&c, 0x10u, a, b);
    CHECK(strncmp(a, "SPD  90", 7) == 0);
    return REPORT();
}
