#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

enum Display_Page
{
	PAGE_TEMP_HUMI = 1,
	PAGE_LIGHT = 2,
	PAGE_CLOCK = 3,
	PAGE_MODE = 4,
	PAGE_LOCK = 99,
};

extern enum Display_Page display_page;

void OledDisplay_PageDisplay();

#endif
