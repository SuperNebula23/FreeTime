#include "displayapp/screens/FlappyBird.h"

#include <algorithm>

using namespace Pinetime::Applications::Screens;

namespace {
  constexpr int16_t birdX = 42;
  constexpr int16_t birdSize = 14;
  constexpr int16_t pipeWidth = 28;
  constexpr int16_t pipeGap = 76;
  constexpr int16_t floorY = 218;
  uint16_t bestScore = 0;
}

FlappyBird::FlappyBird() {
  lv_obj_set_style_local_bg_color(lv_scr_act(), LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, lv_color_hex(0x10232b));
  scoreLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(scoreLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_obj_align(scoreLabel, nullptr, LV_ALIGN_IN_TOP_MID, 0, 8);

  bird = lv_obj_create(lv_scr_act(), nullptr);
  lv_obj_set_size(bird, birdSize, birdSize);
  lv_obj_set_style_local_bg_color(bird, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_YELLOW);
  lv_obj_set_style_local_radius(bird, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_RADIUS_CIRCLE);

  for (auto& pipe : pipes) {
    pipe.top = lv_obj_create(lv_scr_act(), nullptr);
    pipe.bottom = lv_obj_create(lv_scr_act(), nullptr);
    lv_obj_set_style_local_bg_color(pipe.top, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_LIME);
    lv_obj_set_style_local_bg_color(pipe.bottom, LV_OBJ_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_LIME);
  }
  messageLabel = lv_label_create(lv_scr_act(), nullptr);
  lv_obj_set_style_local_text_color(messageLabel, LV_LABEL_PART_MAIN, LV_STATE_DEFAULT, LV_COLOR_WHITE);
  lv_label_set_align(messageLabel, LV_LABEL_ALIGN_CENTER);
  lv_obj_align(messageLabel, nullptr, LV_ALIGN_CENTER, 0, 0);
  gameTask = lv_task_create(RefreshTaskCallback, 35, LV_TASK_PRIO_MID, this);
  ResetGame();
}

FlappyBird::~FlappyBird() {
  lv_task_del(gameTask);
  lv_obj_clean(lv_scr_act());
}

void FlappyBird::ResetGame() {
  score = 0;
  birdY = 110;
  birdVelocity = 0;
  gameOver = false;
  pipes[0].x = 150;
  pipes[0].gapCenter = 105;
  pipes[0].scored = false;
  pipes[1].x = 265;
  pipes[1].gapCenter = 145;
  pipes[1].scored = false;
  lv_label_set_text_static(messageLabel, "");
  lv_obj_align(messageLabel, nullptr, LV_ALIGN_CENTER, 0, 0);
  UpdatePipe(pipes[0]);
  UpdatePipe(pipes[1]);
  Refresh();
}

void FlappyBird::FlapOrRestart() {
  if (gameOver) {
    ResetGame();
  } else {
    birdVelocity = -7;
  }
}

bool FlappyBird::OnButtonPushed() {
  FlapOrRestart();
  return true;
}

bool FlappyBird::OnTouchEvent(TouchEvents event) {
  if (event == TouchEvents::Tap) {
    FlapOrRestart();
    return true;
  }
  return false;
}

void FlappyBird::UpdatePipe(Pipe& pipe) {
  const int16_t topHeight = std::max<int16_t>(0, pipe.gapCenter - pipeGap / 2);
  const int16_t bottomY = pipe.gapCenter + pipeGap / 2;
  lv_obj_set_pos(pipe.top, pipe.x, 0);
  lv_obj_set_size(pipe.top, pipeWidth, topHeight);
  lv_obj_set_pos(pipe.bottom, pipe.x, bottomY);
  lv_obj_set_size(pipe.bottom, pipeWidth, floorY - bottomY);
}

bool FlappyBird::Collides(const Pipe& pipe) const {
  if (birdX + birdSize <= pipe.x || birdX >= pipe.x + pipeWidth) {
    return false;
  }
  const int16_t gapTop = pipe.gapCenter - pipeGap / 2;
  const int16_t gapBottom = pipe.gapCenter + pipeGap / 2;
  return birdY < gapTop || birdY + birdSize > gapBottom;
}

void FlappyBird::EndGame() {
  gameOver = true;
  bestScore = std::max(bestScore, score);
  lv_label_set_text_fmt(messageLabel,
                        "GAME OVER\nScore %u  Best %u\nTap to restart",
                        static_cast<unsigned>(score),
                        static_cast<unsigned>(bestScore));
  lv_obj_align(messageLabel, nullptr, LV_ALIGN_CENTER, 0, 0);
}

void FlappyBird::Refresh() {
  lv_obj_set_pos(bird, birdX, birdY);
  lv_label_set_text_fmt(scoreLabel, "%u   BEST %u", static_cast<unsigned>(score), static_cast<unsigned>(bestScore));
  if (gameOver) {
    return;
  }

  birdVelocity = std::min<int16_t>(birdVelocity + 1, 6);
  birdY += birdVelocity;
  if (birdY < 0 || birdY + birdSize >= floorY) {
    EndGame();
    return;
  }

  for (auto& pipe : pipes) {
    pipe.x -= 2;
    if (!pipe.scored && pipe.x + pipeWidth < birdX) {
      pipe.scored = true;
      ++score;
    }
    if (pipe.x + pipeWidth < 0) {
      pipe.x = 244;
      pipe.gapCenter = static_cast<int16_t>(90 + ((score * 17 + pipe.x) % 70));
      pipe.scored = false;
    }
    UpdatePipe(pipe);
    if (Collides(pipe)) {
      EndGame();
      return;
    }
  }
}