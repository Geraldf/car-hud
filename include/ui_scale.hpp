#pragma once

#include <lvgl.h>
#include "hud_ui.h"

/*
 * The LVGL Pro screens in lib/hud_ui are designed for a 466x466 display.
 * These helpers shrink them for smaller screens at runtime, so the generated
 * files do not have to be edited.
 */
#define UI_DESIGN_WIDTH 466

LV_FONT_DECLARE(roboto_regular_14);
LV_FONT_DECLARE(roboto_bold_21);
LV_FONT_DECLARE(roboto_bold_77);

static inline int32_t ui_scale(int32_t value, int32_t screen_width)
{
  int32_t scaled = value * screen_width / UI_DESIGN_WIDTH;
  if (scaled == 0 && value != 0)
    return value > 0 ? 1 : -1; // keep thin lines visible
  return scaled;
}

/* Call after hud_ui_init() and before the screens are created */
static inline void ui_use_small_fonts()
{
  roboto_regular_24 = (lv_font_t *)&roboto_regular_14;
  roboto_bold_40 = (lv_font_t *)&roboto_bold_21;
  roboto_bold_150 = (lv_font_t *)&roboto_bold_77;
  lv_style_set_text_font(&style_dark, roboto_regular_24); // already set by hud_ui_init()
}

/* Scale sizes, offsets, paddings and arc widths of an object and all its children */
static inline void ui_scale_tree(lv_obj_t *obj, int32_t screen_width)
{
  static const lv_style_prop_t props[] = {
      LV_STYLE_WIDTH, LV_STYLE_HEIGHT, LV_STYLE_X, LV_STYLE_Y,
      LV_STYLE_PAD_TOP, LV_STYLE_PAD_BOTTOM, LV_STYLE_PAD_LEFT, LV_STYLE_PAD_RIGHT,
      LV_STYLE_PAD_ROW, LV_STYLE_PAD_COLUMN, LV_STYLE_ARC_WIDTH};
  static const lv_part_t parts[] = {LV_PART_MAIN, LV_PART_INDICATOR, LV_PART_KNOB};

  if (lv_obj_get_parent(obj)) // the screen itself always fills the display
  {
    for (lv_part_t part : parts)
    {
      for (lv_style_prop_t prop : props)
      {
        lv_style_value_t v = lv_obj_get_style_prop(obj, part, prop);
        if (v.num == 0 || !LV_COORD_IS_PX(v.num))
          continue; // unset, percentage or content size
        v.num = ui_scale(v.num, screen_width);
        lv_obj_set_local_style_prop(obj, prop, v, part);
      }
    }

    if (lv_obj_check_type(obj, &lv_image_class))
    {
      int32_t w = lv_image_get_src_width(obj);
      int32_t h = lv_image_get_src_height(obj);
      lv_obj_set_size(obj, ui_scale(w, screen_width), ui_scale(h, screen_width));
      lv_image_set_inner_align(obj, LV_IMAGE_ALIGN_STRETCH);
    }
  }

  uint32_t count = lv_obj_get_child_count(obj);
  for (uint32_t i = 0; i < count; i++)
    ui_scale_tree(lv_obj_get_child(obj, i), screen_width);
}
