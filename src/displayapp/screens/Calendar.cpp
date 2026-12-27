#include "displayapp/screens/Calendar.h"

#include <chrono>
#include <array>
#include "components/datetime/DateTimeController.h"
#include "components/fs/FS.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr std::array<const char*, 12> monthNames {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  constexpr const char* reminderFile = "/calendar.dat";
}

Calendar::Calendar(Controllers::DateTime& dateTimeController, Controllers::FS& filesystem)
  : dateTimeController {dateTimeController}, filesystem {filesystem}, selectedDate {dateTimeController.CurrentDateTime()} {
  lv_obj_set_style_local_bg_color(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);
  dateLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(dateLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_CYAN);
  lv_obj_set_style_local_text_font(dateLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, &jetbrains_mono_bold_20);
  lv_obj_align(dateLabel, nullptr, LV_ALIGN_IN_TOP_MID, 0, 24);

  previousMonthButton = lv_btn_create(lv_scr_act(), nullptr);
  lv_obj_set_size(previousMonthButton, 34, 30);
  lv_obj_set_pos(previousMonthButton, 12, 20);
  lv_obj_set_event_cb(previousMonthButton, MonthButtonHandler);
  lv_obj_set_user_data(previousMonthButton, this);
  auto* previousLabel = lv_label_create(previousMonthButton, nullptr);
  lv_label_set_text_static(previousLabel, "<");
  lv_obj_align(previousLabel, nullptr, LV_ALIGN_CENTER, 0, 0);

  nextMonthButton = lv_btn_create(lv_scr_act(), nullptr);
  lv_obj_set_size(nextMonthButton, 34, 30);
  lv_obj_set_pos(nextMonthButton, LV_HOR_RES - 46, 20);
  lv_obj_set_event_cb(nextMonthButton, MonthButtonHandler);
  lv_obj_set_user_data(nextMonthButton, this);
  auto* nextLabel = lv_label_create(nextMonthButton, nullptr);
  lv_label_set_text_static(nextLabel, ">");
  lv_obj_align(nextLabel, nullptr, LV_ALIGN_CENTER, 0, 0);

  eventsLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(eventsLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_label_set_align(eventsLabel, LV_LABEL_ALIGN_CENTER);
  lv_obj_align(eventsLabel, nullptr, LV_ALIGN_CENTER, 0, -4);

  reminderButton = lv_btn_create(lv_scr_act(), nullptr);
  lv_obj_set_size(reminderButton, 176, 38);
  lv_obj_set_event_cb(reminderButton, ReminderButtonHandler);
  lv_obj_set_user_data(reminderButton, this);
  reminderButtonLabel = lv_label_create(reminderButton, nullptr);
  lv_label_set_text_static(reminderButtonLabel, "Toggle local reminder");
  lv_obj_align(reminderButtonLabel, nullptr, LV_ALIGN_CENTER, 0, 0);
  lv_obj_align(reminderButton, nullptr, LV_ALIGN_IN_BOTTOM_MID, 0, -20);
  LoadReminder();
  UpdateView();
}

Calendar::~Calendar() {
  lv_obj_clean(lv_scr_act());
}

void Calendar::ReminderButtonHandler(lv_obj_t* object, lv_event_t event) {
  if (event != LV_EVENT_CLICKED) {
    return;
  }
  auto* calendar = static_cast<Calendar*>(lv_obj_get_user_data(object));
  const auto day = std::chrono::floor<std::chrono::days>(calendar->selectedDate).time_since_epoch().count();
  const bool reminderAlreadySet = calendar->reminderEnabled && calendar->reminderDay == day;
  calendar->reminderDay = static_cast<int32_t>(day);
  calendar->reminderEnabled = !reminderAlreadySet;
  calendar->SaveReminder();
  calendar->UpdateView();
}

void Calendar::LoadReminder() {
  lfs_file_t file {};
  std::array<uint8_t, 5> data {};
  if (filesystem.FileOpen(&file, reminderFile, LFS_O_RDONLY) != LFS_ERR_OK) {
    return;
  }
  const int bytesRead = filesystem.FileRead(&file, data.data(), data.size());
  filesystem.FileClose(&file);
  if (bytesRead == static_cast<int>(data.size())) {
    reminderDay = static_cast<int32_t>(static_cast<uint32_t>(data[0]) | (static_cast<uint32_t>(data[1]) << 8) |
                                       (static_cast<uint32_t>(data[2]) << 16) | (static_cast<uint32_t>(data[3]) << 24));
    reminderEnabled = data[4] != 0;
  }
}

void Calendar::SaveReminder() {
  const auto day = static_cast<uint32_t>(reminderDay);
  const std::array<uint8_t, 5> data {static_cast<uint8_t>(day),
                                     static_cast<uint8_t>(day >> 8),
                                     static_cast<uint8_t>(day >> 16),
                                     static_cast<uint8_t>(day >> 24),
                                     static_cast<uint8_t>(reminderEnabled)};
  lfs_file_t file {};
  if (filesystem.FileOpen(&file, reminderFile, LFS_O_WRONLY | LFS_O_CREAT) == LFS_ERR_OK) {
    filesystem.FileSeek(&file, 0);
    filesystem.FileWrite(&file, data.data(), data.size());
    filesystem.FileClose(&file);
  }
}

bool Calendar::OnTouchEvent(TouchEvents event) {
  if (event == TouchEvents::SwipeLeft) {
    selectedDate += std::chrono::days {1};
    UpdateView();
    return true;
  }
  if (event == TouchEvents::SwipeRight) {
    selectedDate -= std::chrono::days {1};
    UpdateView();
    return true;
  }
  return false;
}

void Calendar::UpdateView() {
  const auto date = std::chrono::year_month_day {std::chrono::floor<std::chrono::days>(selectedDate)};
  const auto month = static_cast<unsigned>(date.month());
  const auto day = std::chrono::floor<std::chrono::days>(selectedDate).time_since_epoch().count();
  lv_label_set_text_fmt(dateLabel, "%s %u, %d", monthNames[month - 1], static_cast<unsigned>(date.day()), static_cast<int>(date.year()));
  if (reminderEnabled && reminderDay == day) {
    lv_label_set_text_static(eventsLabel, "No synced events\nLocal reminder:\nPersonal reminder");
  } else {
    lv_label_set_text_static(eventsLabel, "No synced events\nNo local reminder");
  }
  lv_obj_align(eventsLabel, nullptr, LV_ALIGN_CENTER, 0, -4);
}

void Calendar::MonthButtonHandler(lv_obj_t* object, lv_event_t event) {
  if (event != LV_EVENT_CLICKED) {
    return;
  }
  auto* calendar = static_cast<Calendar*>(lv_obj_get_user_data(object));
  calendar->ChangeMonth(object == calendar->nextMonthButton ? 1 : -1);
}

void Calendar::ChangeMonth(int8_t offset) {
  auto date = std::chrono::year_month_day {std::chrono::floor<std::chrono::days>(selectedDate)};
  date += std::chrono::months {offset};
  if (!date.ok()) {
    date = std::chrono::year_month_day_last {date.year(), std::chrono::month_day_last {date.month()}};
  }
  selectedDate = std::chrono::sys_days {date} + std::chrono::hours {12};
  UpdateView();
}