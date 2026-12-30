#include "display.h"
#include "pins.h"

#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMonoBold24pt7b.h>

// GDEY027T91 176x264, SSD1680                                                                                      
GxEPD2_BW<GxEPD2_270_GDEY027T91, GxEPD2_270_GDEY027T91::HEIGHT> display(                                            
    GxEPD2_270_GDEY027T91(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));                                                        
    // Rotation 1: 264 wide x 176 high. Title stays fixed; only this box refreshes.                                     
    static const uint16_t BOX_X = 0, BOX_Y = 30, BOX_W = 264, BOX_H = 146;                                              
    static const uint16_t PARTIALS_PER_FULL = 20;                                                                       
    static uint16_t partialCount = PARTIALS_PER_FULL; // first reading = full refresh                                   
    static void drawFrame() {                                                                                           
    display.fillRect(BOX_X, 0, BOX_W, BOX_Y - 1, GxEPD_WHITE);                                                        
    display.setFont(&FreeMonoBold12pt7b);                                                                             
    display.setCursor(4, 22);                                                                                         
    display.print("AQM   PM ug/m3");                                                                                  
    display.drawHorizontalLine(0, BOX_Y - 1, BOX_W, GxEPD_BLACK);                                                     
}     

void displayBegin() {                                                                                               
    SPI.begin(EPD_CLK, -1, EPD_MOSI, EPD_CS);
    display.init();
    display.setRotation(1);                                                                                           
} 

static void drawValues(const record &rec) {                                                                         
    char line[40];                                                                                                    
    display.fillRect(BOX_X, BOX_Y, BOX_W, BOX_H, GxEPD_WHITE); // blank the box
    display.setFont(&FreeMonoBold24pt7b);                                                                             
    display.setCursor(BOX_X + 4, BOX_Y + 38);                                                                         
    snprintf(line, sizeof(line), "PM2.5 %-6.1f", rec.pm2p5);   // pad blanks old digits                               
    display.print(line);                                                                                              
    display.setFont(&FreeMonoBold12pt7b);                                                                             
    display.setCursor(BOX_X + 4, BOX_Y + 64);                                                                         
    snprintf(line, sizeof(line), "PM1.0 %-6.1f PM10 %-6.1f", rec.pm1p0, rec.pm10p0);
    display.print(line);                                                                                              
    display.setCursor(BOX_X + 4, BOX_Y + 86);                                                                         
    snprintf(line, sizeof(line), "Temp %-5.1f C  RH %-5.1f %%", rec.temperature, rec.humidity);                       
    display.print(line);
    display.setCursor(BOX_X + 4, BOX_Y + 108);                                                                        
    snprintf(line, sizeof(line), "#%-6d %02d:%02d:%02d", rec.seq, rec.hour, rec.min, rec.sec);                        
    display.print(line);                                                                                              
    display.setCursor(BOX_X + 4, BOX_Y + 130);                                                                        
    snprintf(line, sizeof(line), "%.4f %.4f", rec.lat, rec.lon);                                                      
    display.print(line);                                                                                              
}                                                                                                                   
                                                                                                                  
void showBoot(const char *msg) {                                                                                    
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        display.setFont(&FreeMonoBold12pt7b);
        display.setCursor(8, 96);
        display.print(msg);
    } while (display.nextPage());
    partialCount = PARTIALS_PER_FULL;
}

void showReading(const record &rec) {
    if (partialCount >= PARTIALS_PER_FULL) {
        display.setFullWindow();
        display.firstPage();
        do { display.fillScreen(GxEPD_WHITE); drawFrame(); drawValues(rec); } while (display.nextPage());
        partialCount = 0;
    } else {
        display.setPartialWindow(BOX_X, BOX_Y, BOX_W, BOX_H);
        display.firstPage();
        do { drawValues(rec); } while (display.nextPage());
        partialCount++;                                                                                                 
    }                                                                                                                 
}     