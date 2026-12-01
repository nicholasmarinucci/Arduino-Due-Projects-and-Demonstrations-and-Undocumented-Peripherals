uint8_t address[15] = {22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36};
uint8_t data[8] = {40, 41, 42, 43, 44, 45, 46, 47};
uint8_t WE = 50;
uint8_t OE = 51;
uint8_t CE = 52;

uint8_t test_pattern[32768] = {};

bool CE_INVERTED = true; //If your CE pin doens't go through an inverter, make this false

uint16_t errors = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Testing 62256 SRAM...");

  for (int i = 0; i < 15; i++) {
    pinMode(address[i], OUTPUT);
  }
  pinMode(WE, OUTPUT);
  pinMode(OE, OUTPUT);
  pinMode(CE, OUTPUT);
  digitalWrite(WE, HIGH);
  digitalWrite(OE, HIGH);

  if (CE_INVERTED == true) {digitalWrite(CE, LOW);} else {digitalWrite(CE, HIGH);}

  Serial.println("Pins set up, generating test pattern...");

  for (uint16_t addresses = 0; addresses < 32768; addresses++) {
    test_pattern[addresses] = random(0, 256);
  }

  Serial.println("Test pattern generated, writing to chip...");

  chip_on();
  data_output();

  for (uint16_t addresses = 0; addresses < 32768; addresses++) {
    set_address(addresses);
    set_data(test_pattern[addresses]);
    digitalWrite(WE, LOW);
    delayMicroseconds(1);
    digitalWrite(WE, HIGH);
  }

  Serial.println("Chip written, reading back...");

  data_input();

  for (uint16_t addresses = 0; addresses < 32768; addresses++) {
    set_address(addresses);
    digitalWrite(OE, LOW);
    delayMicroseconds(1);
    uint8_t data_outputted = read_data();
    digitalWrite(OE, HIGH);

    if (data_outputted != test_pattern[addresses]) {errors++; Serial.print("Error at address: "); Serial.println(addresses);}
  }

  if (errors > 0) {
    Serial.print("Chip read back, found ");
    Serial.print(errors);
    Serial.println(" errors.");
    Serial.println("Scroll up to see exact error addresses. Replace your chip if there are only a few, and do not change. if there are lots, and appear to change on every test, check your wiring.");
  } else {
    Serial.print("Chip read back, no errors found");
  }
}

void loop() {}

void data_input() {
  for (int i = 0; i < 8; i++) {
    pinMode(data[i], INPUT);
  }
}

void data_output() {
  for (int i = 0; i < 8; i++) {
    pinMode(data[i], OUTPUT);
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

void set_data(uint8_t write_data) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(data[i], LOW);
  }
  for (int i = 0; i < 8; i++) {
    digitalWrite(data[i], (write_data >> i) & 1);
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