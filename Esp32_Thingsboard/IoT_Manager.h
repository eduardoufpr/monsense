/* Projeto Láb. Iot, Conexão Esp32 ao servidor Thingsboard, UFPR - Autor: João André A. da Silva */
#ifndef THINGSBOARD_MANAGER
#define THINGSBOARD_MANAGER

#include "WifiManager.h"
#include <string>
#include <time.h>
#include <Server_Side_RPC.h>
#include <Arduino_MQTT_Client.h>
#include <ThingsBoard.h>
#include <HTTPClient.h>

#ifndef MAX_RPC_CALLBACKS
  #define MAX_RPC_CALLBACKS 2
#endif
String Input(String message);

enum CommType {
   MQTT,
   HTTPS
};

constexpr size_t MEMORY_THRESHOLD = 2000;

class IoT_Manager {
   public:
      CommType commtype;
      IoT_Manager(const char* Server, const char* Token, const uint16_t Port, const uint16_t MeasurementInterval, const std::vector<const char*>* Atributes, const std::array<RPC_Callback, MAX_RPC_CALLBACKS>* callbacks);
      IoT_Manager(const char* Server, const char* Token, const uint16_t Port, const uint16_t MeasurementInterval, const std::vector<const char*>* Atributes);
      bool IsThingsBoardConnected();
      bool NextMeasurement();
      void SendData_MQTT(std::vector<float>& measurement, time_t timestamp=0);
      void SendData_HTTPS(std::vector<float>& measurement, time_t timestamp=0);
      void Initialize(bool startSecondZero=true);
   private:
      bool Init_MQTT(bool SubscribeToRPC=false);
      bool PrepareToSend(std::vector<float>& measurement, time_t& timestamp);
      String GetDataJson2String(unsigned data_list_index);
      const char* ThingsBoard_Server;
      const char* ThingsBoard_Token;
      uint16_t ThingsBoard_Port;
      const uint16_t Measurement_Interval; // Segundos
      static constexpr uint8_t MAX_MESSAGE_SEND_RECEIVE_SIZE = 256U;

      Arduino_MQTT_Client* mqttClient = nullptr;
      ThingsBoard* tb = nullptr;
      const std::array<RPC_Callback, MAX_RPC_CALLBACKS>* Callbacks;
      Server_Side_RPC<MAX_RPC_CALLBACKS, MAX_RPC_CALLBACKS> rpc;
      std::array<IAPI_Implementation*, 1> apis = { &rpc };

      const std::vector<const char*>* AtributesList;
      const uint8_t Atributes_Size;
      std::vector<std::vector<float>> data_list;

      time_t measurement_timestamp = 0; 
      unsigned long currentMillis = 0;
      unsigned long nextCycleMillis = 0;

      static constexpr const char* NTP_SERVER = "pool.ntp.org"; // Servidor para consultar tempo preciso
      static constexpr int32_t GMT = (-3 * 3600); // Fuso do GMT
      static constexpr int8_t DAYLIGHT_OFFSET = 0; // Fuso do horário de verão
};

#endif