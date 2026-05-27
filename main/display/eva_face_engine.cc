#include "eva_face_engine.h"

void EvaFaceEngine::Init(lv_obj_t* parent) {

    left_eye_ = lv_obj_create(parent);

    lv_obj_set_size(left_eye_, 26, 18);

    lv_obj_set_style_radius(left_eye_, LV_RADIUS_CIRCLE, 0);

    lv_obj_set_style_bg_color(left_eye_, lv_color_white(), 0);

    lv_obj_set_style_border_width(left_eye_, 0, 0);

    lv_obj_align(left_eye_, LV_ALIGN_CENTER, -22, 0);

    right_eye_ = lv_obj_create(parent);

    lv_obj_set_size(right_eye_, 26, 18);

    lv_obj_set_style_radius(right_eye_, LV_RADIUS_CIRCLE, 0);

    lv_obj_set_style_bg_color(right_eye_, lv_color_white(), 0);

    lv_obj_set_style_border_width(right_eye_, 0, 0);

    lv_obj_align(right_eye_, LV_ALIGN_CENTER, 22, 0);

    lv_timer_create(
        [](lv_timer_t* t) {
            auto face = static_cast<EvaFaceEngine*>(lv_timer_get_user_data(t));
            face->Update();
        },
        80,
        this
    );
}

void EvaFaceEngine::SetState(EvaState state) {
    state_ = state;
}

void EvaFaceEngine::Update() {

    int eye_h = 18;

    // BLINK
    if (rand() % 80 == 0) {
        blink_phase_ = 1;
    }

    if (blink_phase_ == 1) {
        eye_h = 4;
        blink_phase_ = 2;
    }
    else if (blink_phase_ == 2) {
        eye_h = 1;
        blink_phase_ = 3;
    }
    else if (blink_phase_ == 3) {
        eye_h = 10;
        blink_phase_ = 0;
    }

    switch (state_) {

        case EvaState::Idle:

            lv_obj_set_size(left_eye_, 26, eye_h);

            lv_obj_set_size(right_eye_, 26, eye_h);

            lv_obj_align(left_eye_, LV_ALIGN_CENTER, -22, 0);

            lv_obj_align(right_eye_, LV_ALIGN_CENTER, 22, 0);

            break;

        case EvaState::Listening:

            lv_obj_set_size(left_eye_, 18, eye_h);

            lv_obj_set_size(right_eye_, 30, eye_h);

            lv_obj_align(left_eye_, LV_ALIGN_CENTER, -22, -2);

            lv_obj_align(right_eye_, LV_ALIGN_CENTER, 24, 2);

            break;

        case EvaState::Speaking:

            lv_obj_set_size(left_eye_, 24, eye_h + (rand() % 4));

            lv_obj_set_size(right_eye_, 24, eye_h + (rand() % 4));

            lv_obj_align(left_eye_, LV_ALIGN_CENTER, -22, 0);

            lv_obj_align(right_eye_, LV_ALIGN_CENTER, 22, 0);

            break;

        case EvaState::Curious:

            lv_obj_set_size(left_eye_, 20, eye_h);

            lv_obj_set_size(right_eye_, 34, eye_h);

            lv_obj_align(left_eye_, LV_ALIGN_CENTER, -18, 0);

            lv_obj_align(right_eye_, LV_ALIGN_CENTER, 24, 0);

            break;

        case EvaState::Sleeping:

            lv_obj_set_size(left_eye_, 26, 2);

            lv_obj_set_size(right_eye_, 26, 2);

            break;
    }
}