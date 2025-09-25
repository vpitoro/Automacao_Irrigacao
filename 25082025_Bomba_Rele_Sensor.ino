// Pinos no ESP32-C3 Super Mini
const int PIN_RELE   = 5;   // IN do relé (evite 2,8,9)
const int PIN_SENSOR = 0;   // A0 = GPIO0 (ADC1)

// A maioria dos módulos de relé é ativo-LOW:
const bool RELE_ATIVO_LOW = true;

// Ajuste após medir: valores para 0..4095 no C3
int TH_ON  = 1800;  // ligar bomba (solo seco)
int TH_OFF = 2200;  // desligar (histerese)

const unsigned long MIN_ON_MS  = 10*1000;
const unsigned long MIN_OFF_MS = 30*1000;

bool bomba = false;
unsigned long tChange = 0;

inline void setRelay(bool on){
  if (RELE_ATIVO_LOW) digitalWrite(PIN_RELE, on ? LOW : HIGH);
  else                digitalWrite(PIN_RELE, on ? HIGH : LOW);
}

int readSensorAvg(int n=12){
  long s=0; for(int i=0;i<n;i++){ s+=analogRead(PIN_SENSOR); delay(5); }
  return s/n;
}

void setup(){
  pinMode(PIN_RELE, OUTPUT);
  setRelay(false);               // começa desligado
  Serial.begin(115200);
  analogReadResolution(12);      // 0..4095
  analogSetPinAttenuation(PIN_SENSOR, ADC_11db); // até ~3.9 V
}

void loop(){
  int v = readSensorAvg();
  unsigned long now = millis();

  // Se o seu sensor tiver sentido invertido (maior = mais seco), troque os sinais
  if (!bomba && v <= TH_ON && (now - tChange) > MIN_OFF_MS) {
    bomba = true; tChange = now; setRelay(true);  Serial.println("LIGOU");
  }
  if (bomba && v >= TH_OFF && (now - tChange) > MIN_ON_MS) {
    bomba = false; tChange = now; setRelay(false); Serial.println("DESLIGOU");
  }

  Serial.print("ADC: "); Serial.println(v);
  delay(200);
}
