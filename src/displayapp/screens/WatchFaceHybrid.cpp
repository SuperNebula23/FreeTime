#include "displayapp/screens/WatchFaceHybrid.h"

#include <cmath>
#include "components/datetime/DateTimeController.h"

using namespace Pinetime::Applications::Screens;

WatchFaceHybrid::WatchFaceHybrid(Controllers::DateTime& dateTimeController) : dateTimeController {dateTimeController} {
  constexpr float pi = 3.14159265f;
  for (size_t i = 0; i < markers.size(); ++i) {
    const float angle = (static_cast<float>(i) * pi / 6.0f) - pi / 2.0f;
    markers[i] = lv_obj_create(lv_scr_act(), nullptr);
    lv_obj_set_size(markers[i], i % 3 == 0 ? 8 : 4, i % 3 == 0 ? 8 : 4);
    lv_obj_set_style_local_bg_color(markers[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, i % 3 == 0 ? LV_COLOR_CYAN : LV_COLOR_GRAY);
    lv_obj_set_style_local_radius(markers[i], LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);
    lv_obj_align(markers[i],
           nullptr,
           LV_ALIGN_CENTER,
           static_cast<lv_coord_t>(88.0f * std::cos(angle)),
           static_cast<lv_coord_t>(88.0f * std::sin(angle)));
  }
  timeLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_font(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_42);
  lv_obj_align(timeLabel, nullptr, LV_ALIGN_CENTER, 0, -4);
  dateLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(dateLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_CYAN);
  lv_obj_align(dateLabel, timeLabel, LV_ALIGN_OUT_BOTTOM_MID, 0, 2);
  refreshTask = lv_task_create(RefreshTaskCallback, 1000, LV_TASK_PRIO_MID, this);
  Refresh();
}

WatchFaceHybrid::~WatchFaceHybrid() {
  lv_task_del(refreshTask);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceHybrid::Refresh() {
  lv_label_set_text_fmt(timeLabel,
                        "%02u:%02u",
                        static_cast<unsigned>(dateTimeController.Hours()),
                        static_cast<unsigned>(dateTimeController.Minutes()));
  lv_label_set_text_fmt(dateLabel,
                        "%s %u",
                        dateTimeController.DayOfWeekShortToString(),
                        static_cast<unsigned>(dateTimeController.Day()));
}