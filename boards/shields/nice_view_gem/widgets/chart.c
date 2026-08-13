#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include "chart.h"
#include "../assets/custom_fonts.h"

#define PEPE_X      38  // centered in the freed-up chart area (x:12-124, y:50-110)
#define PEPE_Y      50
#define PEPE_BOUNCE 2   // px of vertical travel while typing
#define WPM_PANIC   80  // wpm threshold for the sweating reaction

LV_IMG_DECLARE(pepe_icon);
LV_IMG_DECLARE(pepe_icon_sleep);

static int8_t bounce_offset = 0;

static void draw_sweat_drop(lv_obj_t *canvas, int x, int y, int size) {
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = LVGL_FOREGROUND;
    dsc.bg_opa = LV_OPA_COVER;
    dsc.radius = size / 2;
    lv_canvas_draw_rect(canvas, x, y, size, size + 2, &dsc);
}

void draw_chart_status(lv_obj_t *canvas, const struct status_state *state)
{
    if (state->wpm > 0) {
        bounce_offset = (bounce_offset == 0) ? -PEPE_BOUNCE : 0;
    } else {
        bounce_offset = 0;
    }

    lv_draw_img_dsc_t img_dsc;
    lv_draw_img_dsc_init(&img_dsc);
    const lv_img_dsc_t *frame = (state->wpm == 0) ? &pepe_icon_sleep : &pepe_icon;
    lv_canvas_draw_img(canvas, PEPE_X, PEPE_Y + bounce_offset, frame, &img_dsc);

    if (state->wpm == 0) {
        // idle - taking a nap
        lv_draw_label_dsc_t label_dsc;
        init_label_dsc(&label_dsc, LVGL_FOREGROUND, &quinquefive_8, LV_TEXT_ALIGN_LEFT);
        lv_canvas_draw_text(canvas, PEPE_X + 62, PEPE_Y + 2, 40, &label_dsc, "Zzz");
    } else if (state->wpm >= WPM_PANIC) {
        // typing too fast - panic sweat
        draw_sweat_drop(canvas, PEPE_X + 62, PEPE_Y + 6, 4);
        draw_sweat_drop(canvas, PEPE_X + 69, PEPE_Y + 16, 3);
    }
}
