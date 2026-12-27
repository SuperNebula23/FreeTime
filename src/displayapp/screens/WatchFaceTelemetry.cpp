#include "displayapp/screens/WatchFaceTelemetry.h"

#include "components/battery/BatteryController.h"
#include "components/datetime/DateTimeController.h"
#include "components/heartrate/HeartRateController.h"
#include "components/motion/MotionController.h"

using namespace Pinetime::Applications::Screens;

WatchFaceTelemetry::WatchFaceTelemetry(Controllers::DateTime& dateTimeController,
                                       const Controllers::Battery& batteryController,
                                       Controllers::MotionController& motionController,
                                       Controllers::HeartRateController& heartRateController)
  : dateTimeController {dateTimeController},
    batteryController {batteryController},
    motionController {motionController},
    heartRateController {heartRateController} {
  timeLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_set_style_local_text_font(timeLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_42);
  lv_obj_align(timeLabel, nullptr, LV_ALIGN_CENTER, 0, -35);
  metricsLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(metricsLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_CYAN);
  lv_label_set_align(metricsLabel, LV_LABEL_ALIGN_CENTER);
  lv_obj_align(metricsLabel, timeLabel, LV_ALIGN_OUT_BOTTOM_MID, 0, 12);
  refreshTask = lv_task_create(RefreshTaskCallback, 1000, LV_TASK_PRIO_MID, this);
  Refresh();
}

WatchFaceTelemetry::~WatchFaceTelemetry() {
  lv_task_del(refreshTask);
  lv_obj_clean(lv_scr_act());
}

void WatchFaceTelemetry::Refresh() {
  lv_label_set_text_fmt(timeLabel,
                        "%02u:%02u",
                        static_cast<unsigned>(dateTimeController.Hours()),
                        static_cast<unsigned>(dateTimeController.Minutes()));
  lv_label_set_text_fmt(metricsLabel,
                        "BAT %u%%   HR %u\nSTEPS %lu",
                        static_cast<unsigned>(batteryController.PercentRemaining()),
                        static_cast<unsigned>(heartRateController.HeartRate()),
                        static_cast<unsigned long>(motionController.NbSteps()));
}