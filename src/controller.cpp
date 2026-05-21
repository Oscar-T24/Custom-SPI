//
// Created by Oscar Tesniere on 20/05/2026.
//
#include <Arduino.h>
// CONTROLLER CODE
// we don't keep track of the number of bits we clocked out, the controller will pull CS high when it knows the frame has gone to the last peripheral
const int P_MOSI = 11;
const int P_MISO = 4;
const int P_CS   = 3;
const int CLK    = 2;

volatile uint8_t bitValue;

const int freq = 1000;
const int period = 1000; // microseconds for 40 Hz

void setup() {
    pinMode(P_MOSI,OUTPUT);
    pinMode(P_MISO,INPUT);
    pinMode(P_CS,OUTPUT);
    pinMode(CLK,OUTPUT);
    tone(CLK, freq);
}

void waitClockLow(){
    while (digitalRead(CLK) == HIGH) {}
}
void waitClockHigh(){
    while (digitalRead(CLK) == LOW){}
}
void waitFallingEdge(){
    waitClockHigh();
    waitClockLow();
}

void waitRisingEdge(){
    waitClockLow();
    waitClockHigh();
}


void loop(){
    uint16_t num = 0b0000000011111111;
    waitFallingEdge();
    digitalWrite(P_CS, LOW);
    for(int i = 15; i>=0;i--){
        uint8_t bitVal = (num >> i) & 1;
        digitalWrite(P_MOSI, bitVal ? HIGH : LOW);
        waitRisingEdge();
        waitFallingEdge();
    }
    digitalWrite(P_CS, HIGH);
    delay(500);
}