#include <DNSServer.h>
#include <ESPUI.h>
#include <Arduino.h>
#include "adf4351.h"
#include <WiFi.h>

/*---- ESPUI ----*/
const byte DNS_PORT = 53;
IPAddress apIP(192, 168, 4, 1);
DNSServer dnsServer;

#define UICOLOR Wetasphalt

const char* ssid = "espui";
const char* password = "espui";

const char* hostname = "ADF-WebUI";

uint16_t mainTab, pllTab, statusLabel, powerSelect, stepSelect;

/*---- ADF4351 ----*/
#define SSPIN 17 // SPI slave select pin
#define ADF_FREQ_MAX  4294967295UL    ///< Maximum Generated Frequency = value of MAX Unsigned Long
#define ADF_FREQ_MIN  137500000UL // Minimum frequency for ADF4350

ADF4351 vfo(SSPIN, SPI_MODE0, 1000000UL , MSBFIRST, ADF_FREQ_MIN, ADF_FREQ_MAX);

#define PLLREFERENCEFREQ 25000000UL
unsigned long freqHz = 400000000UL; // Stores the frequency value, initalized with default frequency



void setFreq(unsigned long inputFreq)
{
    if ( vfo.setf(inputFreq) == 0 ) {
        Serial.print("setf() success freq:") ;
        Serial.println(vfo.cfreq) ;
        ESPUI.updateLabel(statusLabel, String(vfo.cfreq));
    } else {
        Serial.println("setf() error") ;
        ESPUI.updateLabel(statusLabel, "setf() error");
    }
}

void freqNumBox(Control* sender, int type)
{
    float freqFloat = sender->value.toFloat();
    freqHz = freqFloat * 1000000UL;
    Serial.print("freqNumBox: ");
    Serial.println(freqHz);
}

void rCounterDividerNumBox(Control* sender, int type)
{
    int rCounterInt = sender->value.toInt();
    vfo.RCounter = rCounterInt;
    Serial.print("R Counter value: ");
    Serial.println(rCounterInt);
}

void pllEnableSwitch(Control* sender, int value)
{
    switch (value)
    {
    case S_ACTIVE:
        Serial.println("PLL ON");
        vfo.enable();
        setFreq(freqHz);
        break;

    case S_INACTIVE:
        Serial.println("PLL OFF");
        vfo.disable();
        break;
    }
}

void refDoublerSwitch(Control* sender, int value)
{
    switch (value)
    {
    case S_ACTIVE:
        Serial.println("Ref doubler *2 ON");
        vfo.RD2refdouble = 1;
        break;

    case S_INACTIVE:
        Serial.println("Ref doubler *2 OFF");
        vfo.RD2refdouble = 0;
        break;
    }
}

void refDividerSwitch(Control* sender, int value)
{
    switch (value)
    {
    case S_ACTIVE:
        Serial.println("Ref divider /2 ON");
        vfo.RD1Rdiv2 = 1;
        break;

    case S_INACTIVE:
        Serial.println("Ref divider /2 OFF");
        vfo.RD1Rdiv2 = 0;
        break;
    }
}
void selectOutPower(Control* sender, int value)
{
    int powerId = sender->value.toInt();
    vfo.pwrlevel = powerId;
    Serial.print("Power level: ");
    Serial.println(powerId);
}

void selectStepSize(Control* sender, int value)
{
    int stepValue = steps[sender->value.toInt()];
    vfo.ChanStep = stepValue;
    Serial.print("Channel step: ");
    Serial.println(stepValue);
}

void setButton(Control* sender, int type)
{
    if(type == B_DOWN){
        setFreq(freqHz);
    }
}

void labelFunction(Control* sender, int type)
{
    
}

void WebUISetup()
{
    mainTab = ESPUI.addControl(ControlType::Tab, "Main", "Main");
    pllTab = ESPUI.addControl(ControlType::Tab, "PLL Settings", "PLL Settings");

    // Main Tab //
    statusLabel = ESPUI.addControl(ControlType::Label, "Status", "", UICOLOR, mainTab, &labelFunction);

    ESPUI.addControl(ControlType::Switcher, "Enable", "0", ControlColor::UICOLOR, mainTab, &pllEnableSwitch);

    ESPUI.addControl(ControlType::Number, "Frequency - MHz", "400", ControlColor::UICOLOR, mainTab, &freqNumBox);
  
    powerSelect = ESPUI.addControl( ControlType::Select, "Power Level", "0", ControlColor::UICOLOR, mainTab, &selectOutPower);
    ESPUI.addControl( ControlType::Option, "-4 dBm", "0", ControlColor::UICOLOR, powerSelect);
    ESPUI.addControl( ControlType::Option, "-1 dBm", "1", ControlColor::UICOLOR, powerSelect);
    ESPUI.addControl( ControlType::Option, "+2 dBm", "2", ControlColor::UICOLOR, powerSelect);
    ESPUI.addControl( ControlType::Option, "+5 dBm", "3", ControlColor::UICOLOR, powerSelect);
    
    ESPUI.addControl(ControlType::Button, "Settings", "Set", ControlColor::UICOLOR, mainTab, &setButton);

    // PLL Settings Tab //
    ESPUI.addControl(ControlType::Switcher, "Ref doubler *2", "0", ControlColor::UICOLOR, pllTab, &refDoublerSwitch);
    ESPUI.addControl(ControlType::Switcher, "Ref divider /2", "0", ControlColor::UICOLOR, pllTab, &refDividerSwitch);
    ESPUI.addControl(ControlType::Number, "R Counter divider", "1", ControlColor::UICOLOR, pllTab, &rCounterDividerNumBox);

    stepSelect = ESPUI.addControl( ControlType::Select, "Channel Step", "2", ControlColor::UICOLOR, pllTab, &selectStepSize);
    ESPUI.addControl( ControlType::Option, "1 kHz", "0", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "5 kHz", "1", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "10 kHz", "2", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "50 kHz", "3", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "100 kHz", "4", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "500 kHz", "5", ControlColor::UICOLOR, stepSelect);
    ESPUI.addControl( ControlType::Option, "1 MHz", "6", ControlColor::UICOLOR, stepSelect);

    ESPUI.addControl(ControlType::Button, "Settings", "Set", ControlColor::UICOLOR, pllTab, &setButton);

    ESPUI.begin("ADF453x Web UI");
}

void WiFiSetup()
{
    WiFi.setHostname(hostname);

    // try to connect to existing network
    WiFi.begin(ssid, password);
    Serial.print("\n\nTry to connect to existing network");

    {
        uint8_t timeout = 10;

        // Wait for connection, 5s timeout
        do
        {
            delay(500);
            Serial.print(".");
            timeout--;
        } while (timeout && WiFi.status() != WL_CONNECTED);

        // not connected -> create hotspot
        if (WiFi.status() != WL_CONNECTED)
        {
            Serial.print("\n\nCreating hotspot");

            WiFi.mode(WIFI_AP);
            delay(100);
            WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));

            uint32_t chipid = 0;
            for (int i = 0; i < 17; i = i + 8)
            {
                chipid |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
            }

            char ap_ssid[25];
            snprintf(ap_ssid, 26, "ESPUI-%08X", chipid);
            WiFi.softAP(ap_ssid);

            timeout = 5;

            do
            {
                delay(500);
                Serial.print(".");
                timeout--;
            } while (timeout);
        }
    }

    dnsServer.start(DNS_PORT, "*", apIP);

    Serial.println("\n\nWiFi parameters:");
    Serial.print("Mode: ");
    Serial.println(WiFi.getMode() == WIFI_AP ? "Station" : "Client");
    Serial.print("IP address: ");
    Serial.println(WiFi.getMode() == WIFI_AP ? WiFi.softAPIP() : WiFi.localIP());

}

void PLLSetup()
{
    // PLL default settings
    vfo.RD2refdouble = 0 ; ///< ref doubler
    vfo.RCounter = 1 ;  ///< R counter - divides ref
    vfo.RD1Rdiv2 = 0 ;   ///< ref divider
    vfo.ChanStep = steps[2] ;  ///< set to 10 kHz steps
    vfo.pwrlevel = 0 ; ///< sets to -4 dBm output
    vfo.ClkDiv = 150 ;
    vfo.BandSelClock = 80 ;
    
    if ( vfo.setrf(PLLREFERENCEFREQ) ==  0 ) { // sets the reference frequency
        Serial.println("ref freq set") ;
        ESPUI.updateLabel(statusLabel, "ref freq set");
    } else {
        Serial.println("ref freq set error") ;
        ESPUI.updateLabel(statusLabel, "ref freq set error");
    }

    vfo.init();
}

void setup(void)
{
    ESPUI.setVerbosity(Verbosity::VerboseJSON);
    Serial.begin(115200);

    WiFiSetup();
    WebUISetup();
    PLLSetup();
}

void loop(void)
{
    dnsServer.processNextRequest();
}
