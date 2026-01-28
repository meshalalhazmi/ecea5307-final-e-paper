#include "epd_backend.h"

#include "DEV_Config.h"
#include "EPD_4in2_V2.h"
#include "GUI_Paint.h"
#include "fonts.h"

#include <stdlib.h>
#include <string.h>

static UBYTE *g_image = NULL;
static UWORD g_width = 200;
static UWORD g_height = 50;
static UWORD g_x = 0;
static UWORD g_y = 0;

static UDOUBLE image_buffer_size(UWORD width, UWORD height)
{
    UWORD line_bytes = (width % 8 == 0) ? (width / 8) : (width / 8 + 1);
    return (UDOUBLE)line_bytes * height;
}

int epd_backend_init(void)
{
    if (DEV_Module_Init() != 0) {
        return -1;
    }

    EPD_4IN2_V2_Init();
    EPD_4IN2_V2_Clear();

    g_x = (EPD_4IN2_V2_WIDTH - g_width) / 2;
    g_y = (EPD_4IN2_V2_HEIGHT - g_height) / 2;

    UDOUBLE buf_size = image_buffer_size(g_width, g_height);
    g_image = (UBYTE *)malloc(buf_size);
    if (g_image == NULL) {
        return -1;
    }

    Paint_NewImage(g_image, g_width, g_height, 0, WHITE);
    Paint_SelectImage(g_image);
    Paint_Clear(WHITE);

    return 0;
}

int epd_backend_draw_time(const char *time_str)
{
    if (g_image == NULL || time_str == NULL) {
        return -1;
    }

    Paint_SelectImage(g_image);
    Paint_Clear(WHITE);

    size_t len = strlen(time_str);
    int text_width = (int)(len * Font24.Width);
    int x = 0;
    if (text_width < g_width) {
        x = (g_width - text_width) / 2;
    }

    int y = 0;
    if (Font24.Height < g_height) {
        y = (g_height - Font24.Height) / 2;
    }

    Paint_DrawString_EN(x, y, (char *)time_str, &Font24, BLACK, WHITE);
    EPD_4IN2_V2_PartialDisplay(g_image, g_x, g_y, g_width, g_height);

    return 0;
}

void epd_backend_sleep(void)
{
    EPD_4IN2_V2_Sleep();
}

void epd_backend_deinit(void)
{
    if (g_image != NULL) {
        free(g_image);
        g_image = NULL;
    }

    DEV_Module_Exit();
}
