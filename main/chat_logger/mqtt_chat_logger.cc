#include "mqtt_chat_logger.h"

#include <esp_log.h>

#define TAG "MQTT_CHAT"

static const char* MQTT_URI =
    "mqtt://192.168.0.103:1883";

// CAMBIA ARRIBA POR LA IP DE TU MAC

// =====================================================
// SINGLETON
// =====================================================

MqttChatLogger&
MqttChatLogger::Instance() {

    static MqttChatLogger instance;

    return instance;
}

// =====================================================
// INIT
// =====================================================

void MqttChatLogger::Init() {

    if (client_ != nullptr) {

        ESP_LOGW(
            TAG,
            "MQTT already initialized"
        );

        return;
    }

    esp_mqtt_client_config_t mqtt_cfg = {

        .broker = {

            .address = {

                .uri = MQTT_URI
            }
        }
    };

    client_ =
        esp_mqtt_client_init(
            &mqtt_cfg
        );

    if (!client_) {

        ESP_LOGE(
            TAG,
            "FAILED TO CREATE MQTT CLIENT"
        );

        return;
    }

    esp_err_t err =
        esp_mqtt_client_start(
            client_
        );

    if (err != ESP_OK) {

        ESP_LOGE(
            TAG,
            "FAILED TO START MQTT"
        );

        return;
    }

    ESP_LOGI(
        TAG,
        "MQTT LOGGER STARTED"
    );
}

// =====================================================
// STUDENT
// =====================================================

void MqttChatLogger::
PublishStudentMessage(
    const char* message
) {

    if (!client_) {

        ESP_LOGE(
            TAG,
            "MQTT NOT INITIALIZED"
        );

        return;
    }

    ESP_LOGI(
        TAG,
        "Publishing student: %s",
        message
    );

    esp_mqtt_client_publish(
        client_,
        "/student",
        message,
        0,
        1,
        0
    );
}

// =====================================================
// TEACHER
// =====================================================

void MqttChatLogger::
PublishTeacherMessage(
    const char* message
) {

    if (!client_) {

        ESP_LOGE(
            TAG,
            "MQTT NOT INITIALIZED"
        );

        return;
    }

    ESP_LOGI(
        TAG,
        "Publishing teacher: %s",
        message
    );

    esp_mqtt_client_publish(
        client_,
        "/teacher",
        message,
        0,
        1,
        0
    );
}


// #include "mqtt_chat_logger.h"
// #include "esp_log.h"
// #include "cJSON.h"
// #include <time.h>

// static const char* TAG = "MQTT_CHAT";

// static const char* MQTT_URI = "mqtt://192.168.0.103:1883";

// MqttChatLogger& MqttChatLogger::Instance() {
//     static MqttChatLogger instance;
//     return instance;
// }

// void MqttChatLogger::Init() {

//     esp_mqtt_client_config_t config = {};
//     config.broker.address.uri = MQTT_URI;

//     client_ = esp_mqtt_client_init(&config);

//     esp_mqtt_client_start(client_);

//     ESP_LOGI(TAG, "MQTT Started");
// }

// void MqttChatLogger::PublishStudentMessage(const std::string& text) {
//     Publish("xiaozhi/student/text", "student", text);
// }

// void MqttChatLogger::PublishTeacherMessage(const std::string& text) {
//     Publish("xiaozhi/teacher/text", "teacher", text);
// }

// void MqttChatLogger::Publish(const char* topic,
//                              const std::string& role,
//                              const std::string& text) {

//     cJSON* root = cJSON_CreateObject();

//     cJSON_AddStringToObject(root, "role", role.c_str());
//     cJSON_AddStringToObject(root, "text", text.c_str());
//     cJSON_AddNumberToObject(root, "timestamp", time(NULL));

//     char* json = cJSON_PrintUnformatted(root);

//     esp_mqtt_client_publish(
//         client_,
//         topic,
//         json,
//         0,
//         1,
//         0
//     );

//     ESP_LOGI(TAG, "Published: %s", json);

//     cJSON_Delete(root);
//     free(json);
// }
