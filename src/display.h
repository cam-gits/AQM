#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

#include "record.h"

void displayBegin();
void showBoot(const char *msg);
void showReading(const record &rec);

#endif