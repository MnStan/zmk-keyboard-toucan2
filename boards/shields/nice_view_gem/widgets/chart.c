#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include "chart.h"
#include "../assets/custom_fonts.h"

#define PEPE_X 48  // centered in the freed-up chart area (x:12-132, y:60-112)
#define PEPE_Y 62

LV_IMG_DECLARE(pepe_icon);

void draw_chart_status(lv_obj_t *canvas, const struct status_state *state)
{
    lv_draw_img_dsc_t img_dsc;
    lv_draw_img_dsc_init(&img_dsc);
    lv_canvas_draw_img(canvas, PEPE_X, PEPE_Y, &pepe_icon, &img_dsc);
}
