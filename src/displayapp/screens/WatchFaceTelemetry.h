#pragma once

#include <lvgl/lvgl.h>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"

namespace Pinetime::Applications::Screens {
  class WatchFaceTelemetry : public Screen {
  public:
    WatchFaceTelemetry(Controllers::DateTime& dateTimeController,
                       const Controllers::Battery& batteryController,
                       Controllers::MotionController& motionController,
                       Controllers::HeartRateController& heartRateController);
    ~WatchFaceTelemetry() override;
    void Refresh() override;

  private:
    Controllers::DateTime& dateTimeController;
    const Controllers::Battery& batteryController;
    Controllers::MotionController& motionController;
    Controllers::HeartRateController& heartRateController;
    lv_obj_t* timeLabel;
    lv_obj_t* metricsLabel;
    lv_task_t* refreshTask;
  };
}

namespace Pinetime::Applications {
  template <> struct WatchFaceTraits<WatchFace::Telemetry> {
    static constexpr WatchFace watchFace = WatchFace::Telemetry;
    static constexpr const char* name = "Telemetry";
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::WatchFaceTelemetry(controllers.dateTimeController,
                                             controllers.batteryController,
                                             controllers.motionController,
                                             controllers.heartRateController);
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}