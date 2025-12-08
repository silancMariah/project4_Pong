/*
 * input.c
 * Läser tio-switchar och mappar dem till paddelrörelser/knappar.
 * Zeynep Öztürk: implementerade hela switch-avkodningen och debounce-länken.
 * Silan Cetinkaya: integrerade movePaddle()-anropen i main-loopen.
 */

#include "input.h"

//Behöver första tio bitarna bara så låter den här läsa 16 bitar av 32 bitar
static volatile unsigned short* const switches = (volatile unsigned short*)0x04000010;

unsigned short readSwitchState(void)
{
  return (*switches) & 0x03FF;
}

/* ASCII-safe input handler (replaces the previous non-ASCII name). */
void movePaddles(Paddle *left, Paddle *right, unsigned short tioSwitch){
  if (!left || !right){
    return;
  }
  //flyttar vänstra paddeln neråt 
  if (tioSwitch & SWITCH_LEFT_DOWN){
    movePaddle(left,-5);
  }
  //flyttar vänstra paddeln uppåt
  else if(tioSwitch & SWITCH_LEFT_UP){
    movePaddle(left,5);
  }
  //Flyttar högra paddeln neråt
  if(tioSwitch & SWITCH_RIGHT_DOWN){
    movePaddle(right,-5);
  }
  //FLyttar högra paddeln uppåt
  else if(tioSwitch & SWITCH_RIGHT_UP){
    movePaddle(right,5);
  }
}

/*Switch som går upp/ner så länge switchen är på*/
