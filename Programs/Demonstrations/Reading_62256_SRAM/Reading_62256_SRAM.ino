uint8_t address[15] = {22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36};
uint8_t data[8] = {40, 41, 42, 43, 44, 45, 46, 47};
uint8_t WE = 50;
uint8_t OE = 51;
uint8_t CE = 52;

uint8_t data_read[32768] = {};

bool CE_INVERTED = true; //If your CE pin doens't go through an inverter, make this false

void setup() {
  SerialUSB.begin(2000000); //Very fast baud rate to spam terminal with ~2048 lines of data, use NATIVE port, programming port too slow, you'll get garbage on output
  SerialUSB.println("Reading 62256 SRAM...");

  for (int i = 0; i < 15; i++) {
    pinMode(address[i], OUTPUT);
  }
  pinMode(WE, OUTPUT);
  pinMode(OE, OUTPUT);
  pinMode(CE, OUTPUT);
  digitalWrite(WE, HIGH);
  digitalWrite(OE, HIGH);

  if (CE_INVERTED == true) {digitalWrite(CE, LOW);} else {digitalWrite(CE, HIGH);}

  chip_on();
  data_input();

  for (uint16_t addresses = 0; addresses < 32768; addresses++) {
    set_address(addresses);
    digitalWrite(OE, LOW);
    delayMicroseconds(1);
    data_read[addresses] = read_data();
    digitalWrite(OE, HIGH);
  }

  chip_off();
  
  SerialUSB.println("Chip read, contents:");

  for (uint16_t addresses = 0; addresses < 32768; addresses+=16) {
    for (int lines = 0; lines < 16; lines++) {
      SerialUSB.print("0x");
      if (data_read[addresses + lines] < 0x10) {SerialUSB.print("0");}
      SerialUSB.print(data_read[addresses+lines], HEX);
      if ((addresses+lines) != 32767) {SerialUSB.print(", ");}
    }
    SerialUSB.println();
  }
}

void loop() {}

void data_input() {
  for (int i = 0; i < 8; i++) {
    pinMode(data[i], INPUT);
  }
}

void set_address(uint16_t addr) {
  for (int i = 0; i < 15; i++) {
    digitalWrite(address[i], LOW);
  }
  for (int i = 0; i < 15; i++) {
    digitalWrite(address[i], (addr >> i) & 1);
  }
}

uint8_t read_data() {
  uint8_t value = 0;
  for (int i = 0; i < 8; i++) {
    value |= digitalRead(data[i]) << i;
  }
  return value;
}

void chip_on() {
  if (CE_INVERTED == true) {digitalWrite(CE, HIGH);} else {digitalWrite(CE, LOW);}
}

void chip_off() {
  if (CE_INVERTED == true) {digitalWrite(CE, LOW);} else {digitalWrite(CE, HIGH);}
}