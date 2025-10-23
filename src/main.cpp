#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>

// MAC sender
const uint8_t MAC_SENDER_1[] = { 0x5C, 0x01, 0x3B, 0x8A, 0x0C, 0x4C };
const uint8_t MAC_RECEIVER_1[] = { 0xA0, 0xB7, 0x65, 0x25, 0xE9, 0xC4 };

void OnMessageReceived(const uint8_t* mac, const uint8_t* data, int len)
{
    Serial.printf("Packet received from: %02X:%02X:%02X:%02X:%02X:%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    Serial.printf("Bytes received: %d\n", len);

    String payload;
    payload.reserve(len);
    for(auto i = 0; i < len; i++)
    {
        payload += (char)data[i];
    }

    Serial.println(payload);
}

void InitEspNow()
{
    if(esp_now_init() != ESP_OK)
    {
        Serial.println("Error initializing ESP-NOW");
        return;
    }
    else
    {
        esp_now_register_recv_cb(OnMessageReceived);
        Serial.println("ESP-NOW initialized successfully");
    }
}

void setup()
{
    Serial.begin(115200);
    delay(1000);

    WiFi.mode(WIFI_STA);
    
    // Configurar el canal WiFi explícitamente (debe coincidir con el sender)
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
    
    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());
    Serial.println("WiFi channel set to 1");

    InitEspNow();
}

void loop()
{
    // Heartbeat para saber que el programa sigue funcionando
    static unsigned long lastPrint = 0;
    if(millis() - lastPrint > 10000) // cada 10 segundos
    {
        Serial.println("Still listening...");
        lastPrint = millis();
    }
}