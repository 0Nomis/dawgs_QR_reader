#include <Arduino.h>
#include <ESP32QRCodeReader.h>

#include "HardwareSerial.h"   //ny

#define CAMERA_MODEL_AI_THINKER

HardwareSerial camSerial(1); //ny

ESP32QRCodeReader reader{CAMERA_MODEL_AI_THINKER};

void onQrCodeTask(void *pvParameters)
{
  struct QRCodeData qrCodeData;

  while (true)
  {
    if (reader.receiveQrCode(&qrCodeData, 100))
    {
      Serial.println("Found QRCode");
      if (qrCodeData.valid)
      {
        Serial.print("Payload: ");
        Serial.println((const char *)qrCodeData.payload);


        camSerial.println((const char *)qrCodeData.payload);  //ny
      }
      else
      {
        Serial.print("Invalid: ");
        Serial.println((const char *)qrCodeData.payload);


        camSerial.println("INVALID"); //ny
        
      }
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup()
{
  Serial.begin(115200);  //modifierad
  Serial.println();


  camSerial.begin(115200, SERIAL_8N1, -1, 2); //ny

  reader.setup();

  Serial.println("Setup QRCode Reader");

  reader.beginOnCore(1);

  Serial.println("Begin on Core 1");

  xTaskCreate(onQrCodeTask, "onQrCode", 4 * 1024, NULL, 4, NULL);
}

void loop()
{
  delay(100);
}
