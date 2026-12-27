#pragma once

#include <lvgl/lvgl.h>
#include "displayapp/Controllers.h"
#include "displayapp/apps/Apps.h"
#include "displayapp/screens/Screen.h"
#include "Symbols.h"

namespace Pinetime::Applications::Screens {
  class FlappyBird : public Screen {
  public:
    FlappyBird();
    ~FlappyBird() override;
    void Refresh() override;
    bool OnButtonPushed() override;
    bool OnTouchEvent(TouchEvents event) override;

  private:
    struct Pipe {
      lv_obj_t* top;
      lv_obj_t* bottom;
      int16_t x;
      int16_t gapCenter;
      bool scored;
    };

    void FlapOrRestart();
    void ResetGame();
    void EndGame();
    void UpdatePipe(Pipe& pipe);
    bool Collides(const Pipe& pipe) const;

    lv_obj_t* bird;
    lv_obj_t* scoreLabel;
    lv_obj_t* messageLabel;
    Pipe pipes[2];
    lv_task_t* gameTask;
    int16_t birdY = 110;
    int16_t birdVelocity = 0;
    uint16_t score = 0;
    bool gameOver = false;
  };
}

namespace Pinetime::Applications {
  template <> struct AppTraits<Apps::FlappyBird> {
    static constexpr Apps app = Apps::FlappyBird;
    static constexpr const char* icon = Screens::Symbols::play;
    static Screens::Screen* Create(AppControllers&) {
      return new Screens::FlappyBird();
    }
    static bool IsAvailable(Controllers::FS&) { return true; }
  };
}