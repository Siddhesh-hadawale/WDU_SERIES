#include <Arduino.h>
#include "Ext_Var.h"

#include <EEPROM.h>




// #define PRODUCT_SELECTION 0
// #define SUBPRODUCT_SELECTION 1
// #define SAFETY_TEMP 3
// #define CALIBRATION_VALUE 5
// #define PROBE_ERROR 9

// #define SECONDARY_FILL 15
// #define FLOW_CONTROL 17
// #define LEVEL_CONTROL 19
// #define SOLENOID_CONTROL 21
// #define PROBE_CONTROL 23

//----------DEFINATIONS

float primarylogtime_hour=0.0;
float secondarylogtime_hour=0.0;

eepromclass::eepromclass()
{}

void eepromclass::eeprom_defaultvalue()                 // Factory Reset Condition
{
    counter=0.0;
    secondaryyes = 1;          // Secondary fill option enable/disable
    calibration_value=base_calibration[prodtypecounter];
    solenoidoverride=0;
    flowoverride=0;
    leveloverride=0;
    probeoverride=0;
    Heatersafteytemp=80;
    sfill_time = Sfill_default[prodtypecounter];
    optimecounter=0;
    calib_Heater1=0.0;
    temp_error=0.0;
    delay(100);
    eeprom_object.eeprom_datawrite();
}

void eepromclass:: eeprom_update_sensor()
{
    EEPROM.update(FLOW_CONTROL, flowoverride);

    EEPROM.update(LEVEL_CONTROL, leveloverride);

    // EEPROM.update(SOLENOID_CONTROL, solenoidoverride);

    EEPROM.update(PROBE_CONTROL, probeoverride);
}

void eepromclass:: eeprom_datawrite()
{
//   prodtypecounter=1;
//   calibration_value=0.1;
//   Heatersafteytemp=50;
//      temp_error=0.0;
    EEPROM.write(PRODUCT_SELECTION, dduflag);
    
    EEPROM.put(SUBPRODUCT_SELECTION,prodtypecounter);
    
    EEPROM.put(CALIBRATION_VALUE, calibration_value);

    EEPROM.put(SAFETY_TEMP, Heatersafteytemp);
 
    EEPROM.put(PROBE_ERROR, temp_error);

    EEPROM.put(SECONDARY_FILL, secondaryyes);

    EEPROM.put(FLOW_CONTROL, flowoverride);

    EEPROM.put(LEVEL_CONTROL, leveloverride);

    EEPROM.put(SOLENOID_CONTROL, solenoidoverride);

    EEPROM.put(PROBE_CONTROL, probeoverride);

    EEPROM.put(SECONDARY_FILL_TIME, sfill_time);

    EEPROM.put(EEPROM_OPERATING_TIME_ADDR, optimecounter);
}

void eepromclass:: eeprom_primary_heaterlog()
{
    primarylogtime_hour= primarylogtime/60.0;
    // Serial3.print("primarylogtime_hour: ");
    // Serial3.println(primarylogtime_hour);
    // Serial3.print("primarylogtime: ");
    // Serial3.println(primarylogtime);
    EEPROM.put(Primary_Heaterlog, primarylogtime_hour);
}

void eepromclass:: eeprom_secondary_heaterlog()
{
    secondarylogtime_hour= secondarylogtime/60.0;
    // Serial3.print("secondarylogtime_hour: ");
    // Serial3.println(secondarylogtime_hour);
    // Serial3.print("secondarylogtime: ");
    // Serial3.println(secondarylogtime);
    EEPROM.put(Secondary_Heaterlog, secondarylogtime_hour);
}

void eepromclass:: eeprom_product_selection()
{
     EEPROM.write(PRODUCT_SELECTION, dduflag);
}

void eepromclass:: eeprom_subproduct_selection()
{
    EEPROM.put(SUBPRODUCT_SELECTION,prodtypecounter);
}

void eepromclass:: eeprom_calibration_value()
{
    EEPROM.put(CALIBRATION_VALUE, calibration_value);
}

void eepromclass:: eeprom_operating_time()
{
    EEPROM.put(EEPROM_OPERATING_TIME_ADDR, optimecounter);
}

void eepromclass:: eeprom_safety_temperature()
{
    EEPROM.put(SAFETY_TEMP, Heatersafteytemp);
}

void eepromclass:: eeprom_probe_error()
{
    EEPROM.put(PROBE_ERROR, temp_error);
}


void eepromclass :: eeprom_dataread()
{
    dduflag=EEPROM.read(PRODUCT_SELECTION);
    EEPROM.get(SUBPRODUCT_SELECTION,prodtypecounter);
    EEPROM.get(CALIBRATION_VALUE, calibration_value);
    EEPROM.get(EEPROM_OPERATING_TIME_ADDR, optimecounter);
    EEPROM.get(SAFETY_TEMP, Heatersafteytemp);
    EEPROM.get(PROBE_ERROR, temp_error);

    EEPROM.get(SECONDARY_FILL, secondaryyes);

    EEPROM.get(FLOW_CONTROL, flowoverride);

    EEPROM.get(LEVEL_CONTROL, leveloverride);

    EEPROM.get(SOLENOID_CONTROL, solenoidoverride);

    EEPROM.get(PROBE_CONTROL, probeoverride);

    EEPROM.get(SECONDARY_FILL_TIME, sfill_time);

    EEPROM.get(Primary_Heaterlog, primarylogtime_hour);
    EEPROM.get(Secondary_Heaterlog, secondarylogtime_hour);

    primarylogtime = primarylogtime_hour * 60; // Convert hours to minutes
    secondarylogtime = secondarylogtime_hour * 60; // Convert hours to minutes
}

eepromclass eeprom_object= eepromclass();