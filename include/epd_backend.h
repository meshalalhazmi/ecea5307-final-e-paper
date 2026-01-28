#ifndef EPD_BACKEND_H
#define EPD_BACKEND_H

int epd_backend_init(void);
int epd_backend_draw_time(const char *time_str);
void epd_backend_sleep(void);
void epd_backend_deinit(void);

#endif
