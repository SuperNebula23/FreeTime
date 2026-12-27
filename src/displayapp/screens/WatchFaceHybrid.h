#pragma once

#include <array>
#include <lvgl/lvgl.h>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"

namespace Pinetime::Applications::Screens {
  class WatchFaceHybrid : public Screen {
  public:
    explicit WatchFaceHybrid(Controllers::DateTime& dateTimeController);
    ~WatchFaceHybrid() override;
    void Refresh() override;

  private:
    Controllers::DateTime& dateTimeController;
    std::array<lv_obj_t*, 12> markers {};
    lv_obj_t* timeLabel;
    lv_obj_t* dateLabel;
    lv_task_t* refreshTask;
  };
}

namespace Pinetime::Applications {
  template <> struct WatchFaceTraits<WatchFace::Hybrid> {
    static constexpr WatchFace watchFace = WatchFace::Hybrid;
    static constexpr const char* name = "Hybrid";
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::WatchFaceHybrid(controllers.dateTimeController);
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}