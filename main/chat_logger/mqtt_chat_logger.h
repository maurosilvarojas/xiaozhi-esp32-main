#pragma once

#include <string>
#include <mqtt_client.h>

class MqttChatLogger {
public:

    static MqttChatLogger& Instance();

    void Init();

    void PublishStudentMessage(
        const char* message
    );

    void PublishTeacherMessage(
        const char* message
    );

private:

    MqttChatLogger() = default;

    esp_mqtt_client_handle_t client_ = nullptr;
};