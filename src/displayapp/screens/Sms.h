#pragma once

#include <array>
#include <cstdint>
#include <lvgl/lvgl.h>
#include "components/ble/NotificationManager.h"
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "systemtask/SystemTask.h"
#include "Symbols.h"

namespace Pinetime::Controllers {
  class AlertNotificationService;
}

namespace Pinetime::Applications::Screens {
  class Sms : public Screen {
  public:
    Sms(Controllers::NotificationManager& notificationManager, Controllers::AlertNotificationService& alertService);
    ~Sms() override;
    bool OnTouchEvent(TouchEvents event) override;
    bool OnTouchEvent(uint16_t x, uint16_t y) override;
    bool OnButtonPushed() override;

  private:
    static void ActionHandler(lv_obj_t* object, lv_event_t event);
    void HandleAction(lv_obj_t* object);
    void FindLatestSms();
    void NavigateMessages(bool older);
    void UpdateMessage();
    void AppendText(const char* text);
    void SendReply();
    void ClearStroke();

    Controllers::NotificationManager& notificationManager;
    Controllers::AlertNotificationService& alertService;
    Controllers::NotificationManager::Notification::Id currentId = 0;
    bool hasCurrentSms = false;
    bool threadMode = false;
    uint16_t lastTouchY = 0;
    std::array<char, 19> messageBuffer {};
    uint8_t messageLength = 0;
    std::array<lv_obj_t*, 7> actionButtons {};
    std::array<lv_point_t, 24> strokePoints {};
    size_t strokeCount = 0;
    bool drawing = false;
    lv_obj_t* notificationLabel;
    lv_obj_t* messageLabel;
    lv_obj_t* canvas;
    lv_obj_t* strokeLine;
    lv_obj_t* statusLabel;
  };
}

namespace Pinetime::Applications {
  template <> struct AppTraits<Apps::Sms> {
    static constexpr Apps app = Apps::Sms;
    static constexpr const char* icon = Screens::Symbols::bell;
    static Screens::Screen* Create(AppControllers& controllers) {
      return new Screens::Sms(controllers.notificationManager, controllers.systemTask->nimble().alertService());
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}