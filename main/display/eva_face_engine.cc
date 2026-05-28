#include "eva_face_engine.h"

#include <stdlib.h>

void EvaFaceEngine::Init(lv_obj_t* parent) {

    parent_ = parent;

    // =====================================
    // LEFT EYE
    // =====================================

    left_eye_ = lv_obj_create(parent_);

    lv_obj_remove_style_all(left_eye_);

    lv_obj_set_style_bg_color(
        left_eye_,
        lv_color_white(),
        0
    );

    lv_obj_set_style_bg_opa(
        left_eye_,
        LV_OPA_COVER,
        0
    );

    lv_obj_set_style_radius(
        left_eye_,
        LV_RADIUS_CIRCLE,
        0
    );

    // =====================================
    // RIGHT EYE
    // =====================================

    right_eye_ = lv_obj_create(parent_);

    lv_obj_remove_style_all(right_eye_);

    lv_obj_set_style_bg_color(
        right_eye_,
        lv_color_white(),
        0
    );

    lv_obj_set_style_bg_opa(
        right_eye_,
        LV_OPA_COVER,
        0
    );

    lv_obj_set_style_radius(
        right_eye_,
        LV_RADIUS_CIRCLE,
        0
    );

    // =====================================
    // TIMER
    // =====================================

    lv_timer_create(
        [](lv_timer_t* t) {

            auto face =
                static_cast<EvaFaceEngine*>(
                    lv_timer_get_user_data(t)
                );

            face->Update();
        },
        33,
        this
    );

    Update();
}

void EvaFaceEngine::SetState(EvaState state) {

    if (state_ != state) {

        state_ = state;

        last_state_change_ = lv_tick_get();
    }
}

void EvaFaceEngine::ApplyEyes(
    int left_w,
    int left_h,
    int right_w,
    int right_h,
    int left_x,
    int left_y,
    int right_x,
    int right_y
) {

    lv_obj_set_size(
        left_eye_,
        left_w,
        left_h
    );

    lv_obj_set_size(
        right_eye_,
        right_w,
        right_h
    );

    lv_obj_align(
        left_eye_,
        LV_ALIGN_CENTER,
        left_x + (int)look_x_,
        left_y + (int)look_y_
    );

    lv_obj_align(
        right_eye_,
        LV_ALIGN_CENTER,
        right_x + (int)look_x_,
        right_y + (int)look_y_
    );
}

void EvaFaceEngine::Update() {

    tick_++;

    // =====================================
    // RANDOM BLINK
    // =====================================

    if (!blinking_) {

        if (rand() % 120 == 0) {

            blinking_ = true;

            blink_frame_ = 0;
        }
    }

    int blink_height = 18;

    if (blinking_) {

        blink_frame_++;

        if (blink_frame_ < 2) {

            blink_height = 10;

        } else if (blink_frame_ < 4) {

            blink_height = 4;

        } else if (blink_frame_ < 6) {

            blink_height = 1;

        } else if (blink_frame_ < 8) {

            blink_height = 8;

        } else {

            blinking_ = false;

            blink_height = 18;
        }
    }

    // =====================================
    // RANDOM LOOK
    // =====================================

    if (tick_ % 80 == 0) {

        target_look_x_ =
            (rand() % 9) - 4;

        target_look_y_ =
            (rand() % 7) - 3;
    }

    look_x_ +=
        (target_look_x_ - look_x_) * 0.08f;

    look_y_ +=
        (target_look_y_ - look_y_) * 0.08f;

    // =====================================
    // STATES
    // =====================================

    switch (state_) {

        // =================================
        // IDLE
        // =================================

        case EvaState::Idle:

            ApplyEyes(
                26,
                blink_height,
                26,
                blink_height,
                -22,
                0,
                22,
                0
            );

            break;

        // =================================
        // LISTENING
        // =================================

        case EvaState::Listening:

            ApplyEyes(
                18,
                blink_height,
                32,
                blink_height,
                -24,
                -1,
                24,
                1
            );

            break;

        // =================================
        // SPEAKING
        // =================================

        case EvaState::Speaking: {

            int speak_anim =
                rand() % 5;

            ApplyEyes(
                24,
                blink_height + speak_anim,
                24,
                blink_height + speak_anim,
                -22,
                0,
                22,
                0
            );

            break;
        }

        // =================================
        // CURIOUS
        // =================================

        case EvaState::Curious:

            ApplyEyes(
                18,
                blink_height,
                34,
                blink_height,
                -20,
                0,
                24,
                0
            );

            break;

        // =================================
        // SLEEPING
        // =================================

        case EvaState::Sleeping:

            ApplyEyes(
                26,
                2,
                26,
                2,
                -22,
                0,
                22,
                0
            );

            break;
    }

    // =====================================
    // AUTO CURIOUS
    // =====================================

    if (state_ == EvaState::Listening) {

        if (lv_tick_get() - last_state_change_ > 2200) {

            state_ = EvaState::Curious;
        }
    }
}