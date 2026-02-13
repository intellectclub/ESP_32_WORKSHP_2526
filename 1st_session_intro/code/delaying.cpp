#include "delaying.h"
namespace delaying 
{

    bool smartDelay(unsigned long ms)
    {
        static unsigned long startTime = 0;
        static bool delayActive = false;
  
  if (!delayActive) {
    startTime = millis();
    delayActive = true;
    return false;
  }
  
  if (millis() - startTime >= ms) {
    delayActive = false;
    return true;
  }
  
  return false;
    }
}