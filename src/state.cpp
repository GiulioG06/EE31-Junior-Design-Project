#include "state.h"

void setup_state()
{
    wavyColor = "blue";
    turnDirection = wavyColor == "blue";

    state = { state0, 0, false, "black" };

    // set up RGB LED so it can indicate current state
    led.begin();
    led.setBrightness(LED_BRIGHTNESS);
    led.show();
}

void loop_state()
{
    state.nextState(&state);

    // update LED colors
    led.setPixelColor(0, colors[state.currentState]);
    led.show();
}

// move forward until wall detected
void state0(State *s)
{
    // move forward

    if (s->wallDetected)
    {
        // stop
        change_state(s);
    }
}

// turn around
// note: assumes turn function is blocking
void state1(State *s)
{
    // turn around

    change_state(s);
}

// move forward until wavy lane found
void state2(State *s)
{
    // move forward

    // change this to work if bot starts on the other side
    if (s->laneColor == wavyColor)
    {
        turn_90(wavyColor == "blue");
        change_state(s);
    }
}

// follow wavy lane until wall detected
void state3(State *s)
{
    // follow lane

    if (s->wallDetected)
    {
        turn_90(wavyColor == "blue");
        change_state(s);
    }
}

// move forward until yellow lane found
void state4(State *s)
{
    // move forward

    if (s->laneColor == "yellow")
    {
        turn_90(wavyColor == "blue");
        change_state(s);
    }
}

// follow yellow lane
void state5(State *s)
{
    // follow lane

    if (s->wallDetected)
    {
        turn_90(wavyColor == "blue");
        change_state(s);
    }
}

// return to original spot
void state6(State *s)
{
    // move forward
    
    if (s->wallDetected)
    {
        // stop
    }
}

// go to next state
void change_state(State *s)
{
    int nextState = s->currentState++;
    s->nextState = state_functions[nextState];
}