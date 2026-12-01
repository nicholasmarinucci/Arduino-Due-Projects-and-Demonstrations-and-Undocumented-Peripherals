/*
__WFE stands for "wait for event"
When the CPU execeutes this line of code, it stops executing instructions
and enters the sleep state selected with SCB and PMC registers
*/

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  RTTinit();
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.println("S̲L̲E̲E̲P̲ M̲O̲D̲E̲ D̲E̲M̲O̲");
  Serial.println();
  Serial.println("The LED on pin 13 will toggle when CPU is awake, and doing work.");
  Serial.println("When CPU is asleep, LED will not toggle, as CPU is not awake execeuting digitalWrite()");
  Serial.println();

  Serial.println("Setting RTT alarm to 5 seconds ahead, alarm interupt will wake board");
  uint32_t currentTime = RTT->RTT_VR; //Get the current value of RTT
  RTT->RTT_AR = currentTime + 5; //Set the alarm value register to the current value of counter, plus 5

  Serial.print("Going into sleep mode...");
  Serial.println();

  Serial.end(); //Turn off serial, so it doesn't generate interupts to wake CPU prematurely
  NVIC_ClearPendingIRQ(RTT_IRQn); //Clear any pending interupts that may have already fired
  
  sleep();
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(LED_BUILTIN, HIGH);
  delay(100);
  digitalWrite(LED_BUILTIN, LOW);
  delay(100);
}

/*
Sleep mode: The Cortex-M3 CPU core is stopped, but the power stays on.
SRAM, Flash, system clocks, peripheral clocks, and all configured peripherals remain powered and can continue operating.
Timers, UART, SPI, ADC, and interrupts remain available. An interrupt wakes the CPU, which resumes execution after __WFE().

The CPU can be awakened by any enabled interrupt, including external GPIO interrupts, timers, UART, SPI, ADC, SysTick, RTC,
or other peripheral interrupt sources. Execution resumes after __WFE().
*/
void sleep() {
  /*

  Mode         |SLEEPDEEP bit    |PMC LPM bit    |Instruction   |CPU has power 
  -------------|-----------------|---------------|--------------|--------------
  Sleep mode   |0                |0              |WFI or WFE    |Yes           <-- Not deep sleep, not putting power management into sleep, just halting CPU until a event (interrupt) happens
  Wait mode    |0                |1              |WFE           |Yes           
  Backup mode  |1                |0              |WFE           |No            

  */
  SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; //Turn off system ticking interupt, so it stays asleep, millis() will stop also

  SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;   // Not deepsleep, regular sleep
  __WFE();                              // Wait for event (interrupt) to wake board

  SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; //Turn it back on as soon as CPU wakes up
}



//RTT alarm stuff
void RTTinit() {
  pmc_enable_periph_clk(ID_RTT); //Enable the RTT's clock
  NVIC_EnableIRQ(RTT_IRQn); //Allow the RTT interupt to interupt the CPU through Atsam3X8E's NVIC (Nested Vectored Interrupt Controller)

  RTT->RTT_MR = RTT_MR_RTPRES(32768) | RTT_MR_ALMIEN; //Configure the mode register to increment counter every 32768 clock cycles
  //As it uses slow clock, 32768/s, that means it will increment every second, and enable interupt for alarm
  RTT->RTT_SR; // clear any pending RTT status flags
}

void RTT_Handler() { //This code runs on RTT interupt

  RTT->RTT_SR; //Read status register to clear the flags, which clears the interupt flag

  Serial.begin(115200); //Turn serial back on once alarm fires, and CPU wakes up

  Serial.println("RTT Alarm fired, this interupt should wake CPU, and now it should be in loop, toggling LED");
}