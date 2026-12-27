#pragma once

#include <lvgl/lvgl.h>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"

namespace Pinetime::Applications::Screens {
  class WatchFaceGauge : public Screen {
  public:
    WatchFaceGauge(Controllers::DateTime& dateTimeController,
                   const Controllers::Battery& batteryController,
                   Controllers::MotionController& motionController);
    ~WatchFaceGauge() override;
    void Refresh() override;

  private:
    Controllers::DateTime& dateTimeController;
    const Controllers::Battery& batteryController;
    Controllers::MotionController& motionController;
    lv_obj_t* timeLabel;
    lv_obj_t* dateLabel;
    lv_obj_t* stepsLabel;
    lv_obj_t* batteryLabel;
    lv_obj_t* batteryBar;
    lv_task_t* refreshTask;
  };
}

namespace Pinetime::Applications {
  template <> struct WatchFaceTraits<WatchFace::Gauge> {
    static constexpr WatchFace watchFace = WatchFace::Gauge;
    static constexpr const char* name = "Gauge";
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::WatchFaceGauge(controllers.dateTimeController, controllers.batteryController, controllers.motionController);
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}