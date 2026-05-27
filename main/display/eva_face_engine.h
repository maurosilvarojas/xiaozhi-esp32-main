#pragma once

#include <lvgl.h>

enum class EvaState {
    Idle,
    Listening,
    Speaking,
    Curious,
    Sleeping
};

class EvaFaceEngine {
public:
    void Init(lv_obj_t* parent);

    void SetState(EvaState state);

    void Update();

private:
    void DrawEyes(int height, int width);

    void AnimateBlink();

    lv_obj_t* left_eye_ = nullptr;
    lv_obj_t* right_eye_ = nullptr;

    EvaState state_ = EvaState::Idle;

    int eye_width_ = 26;
    int eye_height_ = 18;

    int blink_phase_ = 0;
};