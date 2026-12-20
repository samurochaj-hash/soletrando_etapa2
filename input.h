#ifndef SOLETRANDO_INPUT_H
#define SOLETRANDO_INPUT_H

void Input_Init(void);
int Input_Read(void);

#define BTN_UP      0x0010
#define BTN_RIGHT   0x0020
#define BTN_DOWN    0x0040
#define BTN_LEFT    0x0080
#define BTN_START   0x0008
#define BTN_CROSS   0x0040
#define BTN_TRIANGLE 0x0010

#endif
