#include <SPI.h>
#include <Adafruit_GFX.h>
#include <ILI9488.h>
#include <XPT2046_Touchscreen.h>

#define TFT_CS   6
#define TFT_DC   5
#define TFT_RST  4

#define T_CLK    22
#define T_DIN    26
#define T_DO     27
#define T_CS     24
#define T_IRQ    28

ILI9488 tft = ILI9488(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(T_CS, T_IRQ, T_CLK, T_DIN, T_DO);

#define BROWN    0x5960  // Brown
#define RED      0xF800  // Red
#define GREEN    0x07E0  // Green
#define BLUE     0x001F  // Blue
#define MAGENTA  0xF81F  // Magenta
#define YELLOW   0xFFE0  // Yellowreen
#define CYAN     0x07FF  // Cyan
#define WHITE    0xFFFF  // White
#define BLACK    0x0000  // Black
#define GREY     0x8410  // Grey (Uninvertable grey)


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Touch screen to see coordinates");
  tft.begin();
  startBacklight();
  setBacklight(60);
  tft.setRotation(3);
  tft.fillScreen(BLACK);

  ts.begin();
  ts.setRotation(1);
}

void loop() {
  // Check whether the screen is being touched, T_IRQ only goes low on a real touch, filters noise/very light touches
  if (ts.touched() && digitalRead(T_IRQ) == 0) {
    TS_Point p = ts.getPoint();

    Serial.print("X: ");
    Serial.print(p.x);

    Serial.print("  Y: ");
    Serial.print(p.y);

    Serial.print("  Pressure: ");
    Serial.println(p.z);

    uint16_t x = map(p.x, 250, 3930, 0, 480);
    uint16_t y = map(p.y, 280, 3872, 0, 320);

    tft.fillCircle(x, y, 2, WHITE);

    // Avoid flooding the Serial Monitor with readings
    delay(1);
  }
}

void startBacklight() {
  pmc_enable_periph_clk(ID_TC0); //Enable timer block TC0 clock

  TC0->TC_CHANNEL[0].TC_CMR = //Write to the timer TC0 channel 0 control register the following settings:
    TC_CMR_TCCLKS_TIMER_CLOCK1 | //Set it to MAIN clock divided by 2 once, for 42MHz operation
    TC_CMR_WAVE | //Set it to waveform generation mode, to generate PWM, not measure a pulse with capture mode
    TC_CMR_WAVSEL_UP_RC | //Count mode, here make it is set to count up to RC setting, then reset to 0
    TC_CMR_ACPA_CLEAR | //When the counter reaches RA value, drive the timer TIOA I/O output LOW
    TC_CMR_ACPC_SET; //When the counter reaches RC value (the value it resets at), drive TIOA I/O output HIGH

  TC0->TC_CHANNEL[0].TC_RC = 42000; //Set restart value (RC) to 42000, which with a 42MHz clock, 1000 times a second

  TC0->TC_CHANNEL[0].TC_RA = 21000; //Set TIOA value to 21000, when timer reaches THIS value, do TIOA event, of turning I/O pin off, default 50% brightness

  TC0->TC_CHANNEL[0].TC_CCR = //The TC0 timer control register, controlling channel 0
    TC_CCR_SWTRG | //Reset the counter to whatever arbitrary value it powered up on
    TC_CCR_CLKEN;  //Enable the clock, so it starts running

  // Port disable register PB25, which is DUE board pin 2
  PIOB->PIO_PDR |= PIO_PB25;

  // Port Peripheral A/B select register, select peripheral B, TIOA
  PIOB->PIO_ABSR |= PIO_PB25;
  
  //PB25 (Port B, No.25) is pin 2 on the Arduino DUE board, so timer output is on pin 2, backlight PWM on pin 2
}

void setBacklight(int percent) {
  uint16_t value = map(percent, 0, 100, 0, 41999);
  TC0->TC_CHANNEL[0].TC_RA = value;
}