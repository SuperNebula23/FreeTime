#include "displayapp/screens/Sms.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include "components/ble/AlertNotificationService.h"

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr std::array<const char*, 4> quickReplies {"On my way", "Call you soon", "OK", "Busy"};
  constexpr std::array<const char*, 4> quickReplyLabels {"WAY", "CALL", "OK", "BUSY"};
}

Sms::Sms(Controllers::NotificationManager& notificationManager, Controllers::AlertNotificationService& alertService)
  : notificationManager {notificationManager}, alertService {alertService} {
  lv_obj_set_style_local_bg_color(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_BLACK);

  notificationLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(notificationLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_label_set_long_mode(notificationLabel, LV_LABEL_LONG_DOT);
  lv_obj_set_width(notificationLabel, 220);
  lv_obj_set_height(notificationLabel, 62);
  lv_obj_align(notificationLabel, nullptr, LV_ALIGN_IN_TOP_MID, 0, 4);

  for (size_t i = 0; i < quickReplies.size(); ++i) {
    actionButtons[i] = lv_btn_create(lv_scr_act(), nullptr);
    lv_obj_set_size(actionButtons[i], 54, 28);
    lv_obj_set_pos(actionButtons[i], static_cast<lv_coord_t>(2 + i * 59), 72);
    lv_obj_set_event_cb(actionButtons[i], ActionHandler);
    lv_obj_set_user_data(actionButtons[i], this);
    auto* label = lv_label_create(actionButtons[i], nullptr);
    lv_label_set_text_static(label, quickReplyLabels[i]);
    lv_obj_align(label, nullptr, LV_ALIGN_CENTER, 0, 0);
  }

  messageLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(messageLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_CYAN);
  lv_obj_align(messageLabel, nullptr, LV_ALIGN_IN_TOP_MID, 0, 108);

  canvas = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_size(canvas, 216, 50);
  lv_obj_set_pos(canvas, 12, 143);
  lv_obj_set_style_local_bg_color(canvas, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x20282c));
  lv_obj_set_style_local_border_color(canvas, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_GRAY);
  strokeLine = lv_line_create(lv_scr_act(), nullptr);
  lv_obj_set_pos(strokeLine, 0, 0);
  lv_obj_set_size(strokeLine, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_style_local_line_color(strokeLine, LV_LINE_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_YELLOW);
  lv_obj_set_style_local_line_width(strokeLine, LV_LINE_PART_MAIN, LV_STATE_DEFAULT, 3);

  for (size_t i = 4; i < actionButtons.size(); ++i) {
    actionButtons[i] = lv_btn_create(lv_scr_act(), nullptr);
    lv_obj_set_size(actionButtons[i], 62, 28);
    lv_obj_set_pos(actionButtons[i], static_cast<lv_coord_t>(16 + (i - 4) * 70), 200);
    lv_obj_set_event_cb(actionButtons[i], ActionHandler);
    lv_obj_set_user_data(actionButtons[i], this);
    auto* label = lv_label_create(actionButtons[i], nullptr);
    const char* text = i == 4 ? "DEL" : (i == 5 ? "CLEAR" : "SEND");
    lv_label_set_text_static(label, text);
    lv_obj_align(label, nullptr, LV_ALIGN_CENTER, 0, 0);
  }

  statusLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(statusLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_GRAY);
  lv_label_set_long_mode(statusLabel, LV_LABEL_LONG_DOT);
  lv_obj_set_width(statusLabel, 220);
  lv_obj_set_height(statusLabel, 16);
  lv_obj_align(statusLabel, nullptr, LV_ALIGN_IN_TOP_MID, 0, 125);
  FindLatestSms();
  UpdateMessage();
  lv_label_set_text_static(statusLabel, "Tap header for thread; draw h/i");
}

Sms::~Sms() {
  lv_obj_clean(lv_scr_act());
}

void Sms::FindLatestSms() {
  auto notification = notificationManager.GetLastNotification();
  for (size_t i = 0; notification.valid && i < notificationManager.NbNotifications(); ++i) {
    if (notification.category == Controllers::NotificationManager::Categories::Sms) {
      currentId = notification.id;
      hasCurrentSms = true;
      return;
    }
    notification = notificationManager.GetPrevious(notification.id);
  }
  hasCurrentSms = false;
}

void Sms::NavigateMessages(bool older) {
  if (!hasCurrentSms) {
    return;
  }
  const auto currentNotification = notificationManager.Get(currentId);
  if (!currentNotification.valid) {
    hasCurrentSms = false;
    UpdateMessage();
    return;
  }
  const char* currentTitle = currentNotification.Title();
  if (currentTitle == nullptr) {
    currentTitle = "SMS";
  }
  auto notification = currentNotification;
  for (size_t i = 0; i < notificationManager.NbNotifications(); ++i) {
    notification = older ? notificationManager.GetPrevious(notification.id) : notificationManager.GetNext(notification.id);
    if (!notification.valid) {
      break;
    }
    if (notification.category == Controllers::NotificationManager::Categories::Sms) {
      const char* candidateTitle = notification.Title();
      if (threadMode && std::strcmp(currentTitle, candidateTitle == nullptr ? "SMS" : candidateTitle) != 0) {
        continue;
      }
      currentId = notification.id;
      UpdateMessage();
      return;
    }
  }
}

void Sms::UpdateMessage() {
  if (!hasCurrentSms) {
    lv_label_set_text_static(notificationLabel, "No recent SMS notifications");
    return;
  }
  const auto notification = notificationManager.Get(currentId);
  if (!notification.valid) {
    hasCurrentSms = false;
    lv_label_set_text_static(notificationLabel, "Message expired");
    return;
  }
  const char* title = notification.Title();
  lv_label_set_text_fmt(notificationLabel,
                        "%s%s\n%s",
                        threadMode ? "THREAD: " : "",
                        title == nullptr ? "SMS" : title,
                        notification.Message());
}

void Sms::AppendText(const char* text) {
  while (*text != '\0' && messageLength + 1 < messageBuffer.size()) {
    messageBuffer[messageLength++] = *text++;
  }
  messageBuffer[messageLength] = '\0';
  lv_label_set_text_fmt(messageLabel, "Reply: %s", messageBuffer.data());
}

void Sms::SendReply() {
  if (!hasCurrentSms || messageLength == 0) {
    lv_label_set_text_static(statusLabel, "No SMS selected or reply is empty");
    return;
  }
  const auto notification = notificationManager.Get(currentId);
  if (!notification.valid || notification.category != Controllers::NotificationManager::Categories::Sms) {
    hasCurrentSms = false;
    UpdateMessage();
    lv_label_set_text_static(statusLabel, "Selected SMS is no longer available");
    return;
  }
  if (alertService.SendSmsReply(currentId, messageBuffer.data(), messageLength)) {
    lv_label_set_text_static(statusLabel, "Queued to companion; delivery is unconfirmed");
    messageLength = 0;
    messageBuffer[0] = '\0';
    lv_label_set_text_static(messageLabel, "Reply:");
  } else {
    lv_label_set_text_static(statusLabel, "No compatible BLE reply transport");
  }
}

void Sms::HandleAction(lv_obj_t* object) {
  for (size_t i = 0; i < quickReplies.size(); ++i) {
    if (object == actionButtons[i]) {
      AppendText(quickReplies[i]);
      return;
    }
  }
  if (object == actionButtons[4]) {
    if (messageLength != 0) {
      messageBuffer[--messageLength] = '\0';
      lv_label_set_text_fmt(messageLabel, "Reply: %s", messageBuffer.data());
    }
  } else if (object == actionButtons[5]) {
    messageLength = 0;
    messageBuffer[0] = '\0';
    lv_label_set_text_static(messageLabel, "Reply:");
    lv_label_set_text_static(statusLabel, "");
  } else if (object == actionButtons[6]) {
    SendReply();
  }
}

void Sms::ActionHandler(lv_obj_t* object, lv_event_t event) {
  if (event == LV_EVENT_CLICKED) {
    auto* sms = static_cast<Sms*>(lv_obj_get_user_data(object));
    sms->HandleAction(object);
  }
}

bool Sms::OnTouchEvent(TouchEvents event) {
  if (event == TouchEvents::Tap && drawing) {
    drawing = false;
    if (strokeCount > 1) {
      int16_t minX = strokePoints[0].x;
      int16_t maxX = strokePoints[0].x;
      for (size_t i = 1; i < strokeCount; ++i) {
        minX = std::min<int16_t>(minX, strokePoints[i].x);
        maxX = std::max<int16_t>(maxX, strokePoints[i].x);
      }
      AppendText(maxX - minX > 10 ? "h" : "i");
    }
    ClearStroke();
    return true;
  }
  if (event == TouchEvents::SwipeLeft) {
    NavigateMessages(true);
    return true;
  }
  if (event == TouchEvents::SwipeRight) {
    NavigateMessages(false);
    return true;
  }
  if (event == TouchEvents::Tap && !drawing && lastTouchY < 68 && hasCurrentSms) {
    threadMode = !threadMode;
    UpdateMessage();
    lv_label_set_text_static(statusLabel, threadMode ? "Thread filtered by sender/title" : "Browsing recent SMS");
    return true;
  }
  return false;
}

bool Sms::OnTouchEvent(uint16_t x, uint16_t y) {
  lastTouchY = y;
  if (x < 12 || x > 228 || y < 143 || y > 193) {
    return false;
  }
  drawing = true;
  if (strokeCount == 0 || std::abs(static_cast<int>(strokePoints[strokeCount - 1].x) - x) > 2 ||
      std::abs(static_cast<int>(strokePoints[strokeCount - 1].y) - y) > 2) {
    if (strokeCount < strokePoints.size()) {
      strokePoints[strokeCount++] = {static_cast<lv_coord_t>(x), static_cast<lv_coord_t>(y)};
      if (strokeCount > 1) {
        lv_line_set_points(strokeLine, strokePoints.data(), static_cast<uint16_t>(strokeCount));
      }
    }
  }
  return false;
}

bool Sms::OnButtonPushed() {
  return false;
}

void Sms::ClearStroke() {
  strokeCount = 0;
  strokePoints[0] = {0, 0};
  strokePoints[1] = {0, 0};
  lv_line_set_points(strokeLine, strokePoints.data(), 2);
}