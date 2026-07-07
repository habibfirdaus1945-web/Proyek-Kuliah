#define pin_proximity 34
int value_proxi = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(pin_proximity, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  value_proxi = digitalRead(pin_proximity);
  if (value_proxi == 0){
    Serial.println("Objek terdeteksi");
  }
  else{
    Serial.println("Tidak terdeteksi..");
  }
  // Serial.println(value_proxi);
}
