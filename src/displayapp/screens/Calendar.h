#pragma once

#include <chrono>
#include <lvgl/lvgl.h>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "Symbols.h"

namespace Pinetime::Applications::Screens {
  class Calendar : public Screen {
  public:
    Calendar(Controllers::DateTime& dateTimeController, Controllers::FS& filesystem);
    ~Calendar() override;
    bool OnTouchEvent(TouchEvents event) override;

  private:
    static void ReminderButtonHandler(lv_obj_t* object, lv_event_t event);
    static void MonthButtonHandler(lv_obj_t* object, lv_event_t event);
    void LoadReminder();
    void SaveReminder();
    void ChangeMonth(int8_t offset);
    void UpdateView();

    Controllers::DateTime& dateTimeController;
    Controllers::FS& filesystem;
    std::chrono::system_clock::time_point selectedDate;
    int32_t reminderDay = -1;
    bool reminderEnabled = false;
    lv_obj_t* dateLabel;
    lv_obj_t* eventsLabel;
    lv_obj_t* previousMonthButton;
    lv_obj_t* nextMonthButton;
    lv_obj_t* reminderButton;
    lv_obj_t* reminderButtonLabel;
  };
}

namespace Pinetime::Applications {
  template <> struct AppTraits<Apps::Calendar> {
    static constexpr Apps app = Apps::Calendar;
    static constexpr const char* icon = Screens::Symbols::clock;
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::Calendar(controllers.dateTimeController, controllers.filesystem);
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}