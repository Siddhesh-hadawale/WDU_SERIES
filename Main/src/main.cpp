#include <Arduino.h>
// #include "Lcd_Display.h"
#include "Ext_Var.h"
#include <avr/wdt.h>

#define SOLENOID1 13   // Solenoid valve 1 pin(Water inlet and primary comdenser)
#define SOLENOID2 12   // Solenoid valve 2 pin(Secondary condenser)

uint16_t time_counter=0;       // Counter for process timer
int one_second_counter=0;      // Process elapsed time (seconds)

uint16_t time_counter2=0;      // Additional counter used for errors
int one_second_counter2=0;     // Additional one second counter
uint16_t time_counter3=0;      // Additional counter used for errors
uint16_t time_counter4=0;      // Additional counter used for errors
bool pauseflag=0;              // Pauses process timer

# define PERIOD_EXAMPLE_VALUE (0x00C2)   // Timer period value


void protected_write_io(volatile uint8_t &reg, uint8_t value) {            // Watchdog timer safe register write function
  CCP = CCP_IOREG_gc;
  reg = value;
}

/*================ System Initialization ================*/
void setup() {

    // Clear all reset flags
    RSTCTRL.RSTFR = RSTCTRL_WDRF_bm; // Clear watchdog reset flag onl 
    // Configure watchdog timer: ~8192/1024 = 8s timeout (8192 cycles)
    protected_write_io(WDT.CTRLA, WDT_PERIOD_8KCLK_gc);  
    lcd_object.lcd_setup();    // Initialize LCD
    // Serial3.begin(9600);      // Start serial communication    
    // Serial3.println("Start");    
    eeprom_object.eeprom_update_sensor();// Update EEPROM with Sensors default values
    buttonClass_object.button_setup();  // Initialize button module
    buzzerclass_object.buzzer_setup();  // Initialize buzzer module
    process_object.process_setup();     // Initialize process control
    PT100_object.PT100_setup();         // Initialize PT100 senso 
    eeprom_object.eeprom_dataread();    // Read saved EEPROM settings


    if(solenoidoverride)
    {
      digitalWrite(SOLENOID1,HIGH);
      if(dduflag)
      {
      digitalWrite(SOLENOID2,HIGH);
      }
    }

    
    if(dduflag >1 || dduflag<0)
    {
      dduflag=0;
      EEPROM.write(PRODUCT_SELECTION, dduflag);                       
    }
    if(prodtypecounter >2 || prodtypecounter<0)
    {
      prodtypecounter=0;
      EEPROM.put(SUBPRODUCT_SELECTION,prodtypecounter);
    }

    delay(10);
    variant=((prodtype[prodtypecounter])/10);  
    Max_liter=(optime[optimecounter])*(variant/10.0) ;
    cli();                              // Disable interrupts during timer setu 
    TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;                           // Enable timer overflow interrupt
    TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;                   // Set timer in normal mode
    TCA0.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);                      // Disable event counting
    TCA0.SINGLE.PER = PERIOD_EXAMPLE_VALUE;                            // Load timer period value
    TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV1024_gc | TCA_SINGLE_ENABLE_bm; // Set clock prescaler and enable time 
    sei();                              // Enable global interrupts
}


/*================ Timer Overflow Interrupt ================*/
ISR(TCA0_OVF_vect)
{
  if(heater1_time)
  {
    time_counter3++;
    if (time_counter3 >= 4800)            // Check if ~1 minute elapsed
  {
    primarylogtime++;            // Increment Additional timer seconds
    time_counter3=0;                  // Reset additional counter
  }

  }

  if(heater2_time)
  {
    time_counter4++;
    if (time_counter4 >= 4800)            // Check if ~1 minute elapsed
  {
    secondarylogtime++;            // Increment Additional timer seconds
    time_counter4=0;                  // Reset additional counter
  }

  }

  time_counter2++;                    // Increment Additional timer

  if (time_counter2 >= 80)            // Check if ~1 second elapsed
  {
    one_second_counter2++;            // Increment Additional timer seconds
    time_counter2=0;                  // Reset additional counter
  }

  if((process_flag || secondarytimerflag || preheat_flag) && !pauseflag) // Run timer when process active
  {
    time_counter++;                   // Increment process timer

    if (time_counter >= 80)           // Check if ~1 second elapsed
    {
      one_second_counter++;           // Increment process seconds
      
      //Serial3.println(one_second_counter); // Debug print
      time_counter=0;                 // Reset process counter
    }
  }

  TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm; // Clear interrupt flag
}


/*================ Main Execution Loop ================*/
void loop()
{
  // Serial3.println("Start");
  __builtin_avr_wdr();                // Watchdog timer reset to prevent system reset

  lcd_object.lcd_display();           // Update LCD screen
  
  buttonClass_object.button_ticks();  // Process button events
  buzzerclass_object.buzzer_update(); // Update buzzer state,Secondary heater start and stop ticker
  lcd_object.lcd_blink_update();      // Update LCD blinking during Error page
  process_object.ticker_update();     // Update process-related timers
  PT100_object.read_temperature();    // Read temperature from sensor
}