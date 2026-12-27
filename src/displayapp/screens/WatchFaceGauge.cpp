#include "displayapp/screens/WatchFaceGauge.h"

#include "components/battery/BatteryController.h"
#include "components/datetime/DateTimeController.h"
#include "components/motion/MotionController.h"

using namespace Pinetime::Applications::Screens;

WatchFaceGauge::WatchFaceGauge(Controllers::DateTime& dateTimeController,
                               const Controllers::Battery& batteryController,
                               Controllers::MotionController& motionController)
  : dateTimeController {dateTimeController}, batteryController {batteryController}, motionController {motionController} {
  lv_obj_set_style_local_bg_color(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  timeLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_font(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_42);
  lv_obj_align(timeLabel, nullptr, LV_ALIGN_CENTER, 0, -42);

  dateLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(dateLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_GRAY);
  lv_obj_align(dateLabel, timeLabel, LV_ALIGN_OUT_BOTTOM_MID, 0, 4);

  stepsLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(stepsLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_CYAN);
  lv_obj_align(stepsLabel, nullptr, LV_ALIGN_IN_BOTTOM_LEFT, 12, -22);

  batteryLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(batteryLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_align(batteryLabel, nullptr, LV_ALIGN_IN_BOTTOM_RIGHT, -12, -22);

  batteryBar = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_size(batteryBar, 190, 8);
  lv_obj_set_style_local_bg_color(batteryBar, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_LIME);
  lv_obj_set_style_local_radius(batteryBar, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, 4);
  lv_obj_align(batteryBar, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, -4);
  refreshTask = lv_task_create(RefreshTaskCallback, 1000, LV_TASK_PRIO_MID, this);
  Refresh();
}

WatchFaceGauge::~WatchFaceGauge() {
  lv_task_del(refreshTask);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceGauge::Refresh() {
  lv_label_set_text_fmt(timeLabel,
                        "%02u:%02u",
                        static_cast<unsigned>(dateTimeController.Hours()),
                        static_cast<unsigned>(dateTimeController.Minutes()));
  lv_label_set_text_fmt(dateLabel,
                        "%s  %u %s",
                        dateTimeController.DayOfWeekShortToString(),
                        static_cast<unsigned>(dateTimeController.Day()),
                        dateTimeController.MonthShortToString());
  lv_label_set_text_fmt(stepsLabel, "STEPS %lu", static_cast<unsigned long>(motionController.NbSteps()));
  const auto percent = batteryController.PercentRemaining();
  lv_label_set_text_fmt(batteryLabel, "%u%%", static_cast<unsigned>(percent));
  lv_obj_set_width(batteryBar, static_cast<lv_coord_t>((190 * percent) / 100));
  lv_obj_set_style_local_bg_color(batteryBar, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, percent <= 20 ? LV_COLOR_RED : LV_COLOR_LIME);
}