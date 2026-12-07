#define BT_RX_PIN 10

#define BT_TX_PIN 11

#define BT_BAUD 9600

#define LED1_PIN 13

#define LED2_PIN 12

#define LED3_PIN 8

#define LED4_PIN 7

SoftwareSerial bt (BT_RX_PIN, BT_TX_PIN);

void setup() {

pinMode(LED1_PIN, OUTPUT);

pinMode(LED2_PIN, OUTPUT);

pinMode(LED3_PIN, OUTPUT);

pinMode(LED4_PIN, OUTPUT);

digitalWrite(LED1_PIN, LOW);

digitalWrite(LED2_PIN, LOW);

digitalWrite(LED3_PIN, LOW);

digitalWrite(LED4_PIN, LOW);

bt.begin(BT_BAUD);

void loop() {

if (bt.available()) {

char c = bt.read();

switch (c) {

case '1': digitalWrite(LED1_PIN, HIGH); break;

case '2': digitalWrite(LED2_PIN, HIGH); break;

case '3': digitalWrite(LED3_PIN, HIGH); break;

case '4': digitalWrite(LED4_PIN, HIGH); break;

case '0':

digitalWrite(LED1_PIN, LOW);

digitalWrite(LED2_PIN, LOW);

digitalWrite(LED3_PIN, LOW);

digitalWrite(LED4_PIN, LOW);

break;