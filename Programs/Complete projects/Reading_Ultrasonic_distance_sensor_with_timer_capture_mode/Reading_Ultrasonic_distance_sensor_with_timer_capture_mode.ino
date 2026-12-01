#include <Arduino.h>

#define trigger 3

uint32_t startTime;
uint32_t status;
uint32_t endTime;
uint32_t pulseWidth;
float pulseWidthUs;
uint32_t distanceCM;

void setup() {
  Serial.begin(115200);
  pinMode(trigger, OUTPUT);

  pmc_enable_periph_clk(ID_TC0); //Turn on timer block 0 clock

  TC0->TC_CHANNEL[0].TC_CMR = //Timer channel 0 mode register
    TC_CMR_TCCLKS_TIMER_CLOCK4 | //Divide 84MHz main clock once, so 42MHz clock for timer
    TC_CMR_LDRA_RISING | //Put timer value into RA regiser, when TIO goes HIGH
    TC_CMR_LDRB_FALLING; //Put the timer value into RB register, when TIO goes LOW

  TC0->TC_CHANNEL[0].TC_CCR = //Timer channel 0 mode register
    TC_CCR_SWTRG | //Reset counter to whatever arbitrary value it got when powered up
    TC_CCR_CLKEN;  //Enable channel 0's clock to start up counter

  // Port disable register PB25, which is DUE board pin 2
  PIOB->PIO_PDR |= PIO_PB25;

  // Port Peripheral A/B select register, select peripheral B, TIOB
  PIOB->PIO_ABSR |= PIO_PB25;
}


void loop() {

  triggerUltrasound();

  status = TC0->TC_CHANNEL[0].TC_SR; //Get status register (need to read RA and RB ready flags)

  if (status & TC_SR_LDRAS) { //Use the loaded register A status bit mask, to get the 1 bit

    startTime = TC0->TC_CHANNEL[0].TC_RA; //If data is in it, get it and put into start time
  }


  if (status & TC_SR_LDRBS) { //Same thing to get the other register's data

    endTime = TC0->TC_CHANNEL[0].TC_RB; //Put it into endTime value

    pulseWidth = endTime - startTime; //Calculate pulse width, we now have both values

    pulseWidthUs = pulseWidth * (128.0f / 84.0f);

    distanceCM = pulseWidthUs * 0.01715;

    Serial.print("Pulse width: ");
    Serial.print(pulseWidthUs);
    Serial.print(" μS | ");

    Serial.print("Distance: ");
    Serial.print(distanceCM);
    Serial.println(" CM");
  }
}

void triggerUltrasound() {
  digitalWrite(trigger, LOW);
  delay(2);
  digitalWrite(trigger, HIGH);
  delay(10);
}