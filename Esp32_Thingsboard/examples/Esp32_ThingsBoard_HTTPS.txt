/* Projeto Láb. Iot, Conexão Esp32 ao servidor Thingsboard, UFPR - Autor: João André A. da Silva */
#define ENCRYPTED true

#include "WifiManager.h"
#include "IoT_Manager.h"
#include "WifiCredentials.h"

#define THINGSBOARD_SERVER "tb.eletrica.ufpr.br"
#define THINGSBOARD_TOKEN "8ob8VfviVIWoNUwFK1MY"
#define THINGSBOARD_PORT 443
#define MEASUREMENT_INTERVAL 30 // segundos

// Seus atributos para enviar seus respectivos valores. Os atributos do dispositivo no ThingsBoard devem estar com o mesmo nome
std::vector<const char*> DEVICE_ATRIBUTES = {
	"Temperature",
	"humidity"
};

IoT_Manager* device_HTTPS = nullptr;

void setup() {
	Serial.begin(115200);
	delay(1000); // Tempo para iniciar o Serial

	WifiManager::SetStationMode();
	WifiManager::SetWifiCredentials(eduroam);
	WifiManager::LoginWifi();

	device_HTTPS = new IoT_Manager(THINGSBOARD_SERVER, THINGSBOARD_TOKEN, THINGSBOARD_PORT, MEASUREMENT_INTERVAL, &DEVICE_ATRIBUTES);
	bool startSecondZero = true;
	device_HTTPS->Initialize(startSecondZero);
}

void loop()
{
	if (device_HTTPS->NextMeasurement()) {
		Serial.println("Novo ciclo.");

		// Código de medição
		std::vector<float> medicao = { random(5.0f, 20.0f), random(40.0f, 70.0f) }; // temperatura e umidade respectivamente. Devem ser na mesma ordem que DEVICE_ATRIBUTES
		device_HTTPS->SendData_HTTPS(medicao);
	}
}
