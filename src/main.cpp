#include <color_sensing.h>

void setup()
{
    Serial.begin(115200);
    setup_color_sensing();
}

void loop()
{
    loop_color_sensing();
}