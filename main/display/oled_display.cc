#include "oled_display.h"
#include "assets/lang_config.h"
#include "lvgl_theme.h"
#include "lvgl_font.h"

#include <string>
#include <algorithm>

#include <esp_log.h>
#include <esp_err.h>
#include <esp_lvgl_port.h>
#include <font_awesome.h>

#include "eva_face_engine.h"
#include "chat_logger/mqtt_chat_logger.h"

#define TAG "OledDisplay"

// ======================================================
// EVA FACE ENGINE
// ======================================================

EvaFaceEngine* face_engine_ = nullptr;

// ======================================================
// STATUS
// ======================================================

void OledDisplay::SetStatus(const char* status) {

    if (!face_engine_) {
        return;
    }

    if (strcmp(status, Lang::Strings::STANDBY) == 0) {

        face_engine_->SetState(EvaState::Idle);

    } else if (strcmp(status, Lang::Strings::LISTENING) == 0) {

        face_engine_->SetState(EvaState::Listening);

    } else if (strcmp(status, Lang::Strings::SPEAKING) == 0) {

        face_engine_->SetState(EvaState::Speaking);

    } else {

        face_engine_->SetState(EvaState::Idle);
    }
}

// ======================================================
// 128x64 UI
// ======================================================

void OledDisplay::SetupUI_128x64() {

    

    if (!lvgl_port_lock(1000)) {
        ESP_LOGE(TAG, "LVGL LOCK FAILED");
        return;
    }

    lv_display_t* disp = lv_display_get_default();

    if (!disp) {
        ESP_LOGE(TAG, "DISPLAY NULL");
        lvgl_port_unlock();
        return;
    }

    lv_obj_t* screen =
        lv_display_get_screen_active(disp);

    if (!screen) {
        ESP_LOGE(TAG, "SCREEN NULL");
        lvgl_port_unlock();
        return;
    }

    // ======================================================
    // BLACK BACKGROUND
    // ======================================================

    lv_obj_set_style_bg_color(
        screen,
        lv_color_black(),
        0
    );

    lv_obj_set_style_bg_opa(
        screen,
        LV_OPA_COVER,
        0
    );

    // REMOVE DEFAULT BORDER

    lv_obj_set_style_border_width(
        screen,
        0,
        0
    );

    // ======================================================
    // CREATE EVA FACE
    // ======================================================

    face_engine_ = new EvaFaceEngine();

    if (!face_engine_) {

        ESP_LOGE(TAG, "FAILED TO CREATE EVA FACE");

        lvgl_port_unlock();

        return;
    }

    face_engine_->Init(screen);

    // ======================================================
    // FORCE REFRESH
    // ======================================================

    lv_refr_now(disp);

    lvgl_port_unlock();

    ESP_LOGI(TAG, "EVA FACE INITIALIZED");
}

// ======================================================
// FONTS
// ======================================================

LV_FONT_DECLARE(BUILTIN_TEXT_FONT);
LV_FONT_DECLARE(BUILTIN_ICON_FONT);
LV_FONT_DECLARE(font_awesome_30_1);

// ======================================================
// CONSTRUCTOR
// ======================================================

OledDisplay::OledDisplay(
    esp_lcd_panel_io_handle_t panel_io,
    esp_lcd_panel_handle_t panel,
    int width,
    int height,
    bool mirror_x,
    bool mirror_y)

    : panel_io_(panel_io),
      panel_(panel) {

    width_ = width;
    height_ = height;

    auto text_font =
        std::make_shared<LvglBuiltInFont>(
            &BUILTIN_TEXT_FONT
        );

    auto icon_font =
        std::make_shared<LvglBuiltInFont>(
            &BUILTIN_ICON_FONT
        );

    auto large_icon_font =
        std::make_shared<LvglBuiltInFont>(
            &font_awesome_30_1
        );

    auto dark_theme = new LvglTheme("dark");

    dark_theme->set_text_font(text_font);
    dark_theme->set_icon_font(icon_font);
    dark_theme->set_large_icon_font(
        large_icon_font
    );

    auto& theme_manager =
        LvglThemeManager::GetInstance();

    theme_manager.RegisterTheme(
        "dark",
        dark_theme
    );

    current_theme_ = dark_theme;

    // ======================================================
    // INIT LVGL
    // ======================================================

    ESP_LOGI(TAG, "Initialize LVGL");

    lvgl_port_cfg_t port_cfg =
        ESP_LVGL_PORT_INIT_CONFIG();

    port_cfg.task_priority = 1;
    port_cfg.task_stack = 6144;

#if CONFIG_SOC_CPU_CORES_NUM > 1
    port_cfg.task_affinity = 1;
#endif

    lvgl_port_init(&port_cfg);

    // ======================================================
    // OLED DISPLAY
    // ======================================================

    ESP_LOGI(TAG, "Adding OLED display");

    const lvgl_port_display_cfg_t display_cfg = {

        .io_handle = panel_io_,
        .panel_handle = panel_,
        .control_handle = nullptr,

        .buffer_size =
            static_cast<uint32_t>(
                width_ * height_
            ),

        .double_buffer = false,
        .trans_size = 0,

        .hres =
            static_cast<uint32_t>(width_),

        .vres =
            static_cast<uint32_t>(height_),

        .monochrome = true,

        .rotation = {

            .swap_xy = false,
            .mirror_x = mirror_x,
            .mirror_y = mirror_y,
        },

        .flags = {

            .buff_dma = 1,
            .buff_spiram = 0,
            .sw_rotate = 0,
            .full_refresh = 0,
            .direct_mode = 0,
        },
    };

    display_ = lvgl_port_add_disp(
        &display_cfg
    );

    if (display_ == nullptr) {

        ESP_LOGE(TAG, "FAILED TO ADD DISPLAY");

        return;
    }

    // ======================================================
    // OLED COLOR INVERSION
    // ======================================================

    esp_lcd_panel_invert_color(
        panel_,
        true
    );

    ESP_LOGI(TAG, "OLED INVERT ENABLED");
}

// ======================================================
// SETUP UI
// ======================================================

void OledDisplay::SetupUI() {

    if (setup_ui_called_) {

        ESP_LOGW(
            TAG,
            "SetupUI already called"
        );

        return;
    }

    Display::SetupUI();

    if (height_ == 64) {

        SetupUI_128x64();

    } else {

        SetupUI_128x32();
    }
}

// ======================================================
// DESTRUCTOR
// ======================================================

OledDisplay::~OledDisplay() {

    if (face_engine_) {

        delete face_engine_;

        face_engine_ = nullptr;
    }

    if (panel_ != nullptr) {

        esp_lcd_panel_del(panel_);
    }

    if (panel_io_ != nullptr) {

        esp_lcd_panel_io_del(panel_io_);
    }

    lvgl_port_deinit();
}

// ======================================================
// LOCK
// ======================================================

bool OledDisplay::Lock(int timeout_ms) {

    return lvgl_port_lock(timeout_ms);
}

// ======================================================
// UNLOCK
// ======================================================

void OledDisplay::Unlock() {

    lvgl_port_unlock();
}

// ======================================================
// CHAT MESSAGE
// ======================================================

void OledDisplay::SetChatMessage(
    const char* role,
    const char* content) {

    if (!role || !content) {
        return;
    }

    ESP_LOGI(
        TAG,
        "CHAT [%s]: %s",
        role,
        content
    );

    std::string role_str(role);

    std::transform(
        role_str.begin(),
        role_str.end(),
        role_str.begin(),
        ::tolower
    );

    // =========================================
    // STUDENT MESSAGE
    // =========================================

    if (role_str == "user" ||
        role_str == "student") {
        
         ESP_LOGI(TAG, "PUBLICANDO STUDENT MQTT");
        MqttChatLogger::Instance()
            .PublishStudentMessage(content);
    }

    // =========================================
    // TEACHER / ASSISTANT MESSAGE
    // =========================================

    else if (role_str == "assistant" ||
             role_str == "teacher") {

         ESP_LOGI(TAG, "PUBLICANDO TEACHER MQTT");
        MqttChatLogger::Instance()
            .PublishTeacherMessage(content);
    }
}

// ======================================================
// 128x32 FALLBACK
// ======================================================

void OledDisplay::SetupUI_128x32() {

    ESP_LOGW(
        TAG,
        "128x32 MODE NOT IMPLEMENTED"
    );
}

// ======================================================
// EMOTION
// ======================================================

void OledDisplay::SetEmotion(
    const char* emotion) {

    // Optional future feature
}

// ======================================================
// THEME
// ======================================================

void OledDisplay::SetTheme(
    Theme* theme) {

    current_theme_ = theme;
}