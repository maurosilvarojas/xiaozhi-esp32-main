#pragma once

#include <lvgl.h>
#include <stdlib.h>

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

    // =========================================
    // LVGL
    // =========================================

    lv_obj_t* parent_ = nullptr;

    lv_obj_t* left_eye_ = nullptr;

    lv_obj_t* right_eye_ = nullptr;

    // =========================================
    // STATE
    // =========================================

    EvaState state_ = EvaState::Idle;

    uint32_t tick_ = 0;

    uint32_t last_state_change_ = 0;

    // =========================================
    // BLINK SYSTEM
    // =========================================

    bool blinking_ = false;

    int blink_frame_ = 0;

    // =========================================
    // LOOK SYSTEM
    // =========================================

    float look_x_ = 0;

    float look_y_ = 0;

    float target_look_x_ = 0;

    float target_look_y_ = 0;

    // =========================================
    // HELPERS
    // =========================================

    void ApplyEyes(
        int left_w,
        int left_h,
        int right_w,
        int right_h,
        int left_x,
        int left_y,
        int right_x,
        int right_y
    );
};