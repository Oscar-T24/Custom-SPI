//
// Created by Oscar Tesniere on 20/05/2026.
//
// PERIPHERAL CODE
// This peripheral can be implemented into a daisy-chain
// we don't keep track of the number of bits we clocked out, the controller will pull CS high when it knows the frame has gone to the last peripheral
#include <Arduino.h>

const int P_MOSI = 11;
const int P_MISO = 4;
const int P_CS   = 3;
const int CLK    = 2;

volatile uint8_t tempBit;
volatile uint8_t shiftRegister = 0b00000000;
volatile bool ready;

void release() {
    ready = true;
}

void process(){
    if(digitalRead(P_CS) == HIGH){return;}
    if(digitalRead(CLK)==HIGH){
        tempBit = (shiftRegister >> 7) & 1; // keep the last bit (MSB since its MSB first)
        shiftRegister = (shiftRegister << 1) | digitalRead(P_MOSI);
        digitalWrite(P_MISO,tempBit == 1 ? HIGH : LOW);  // clock out the temp bit and keep going
        // since the next slave samples on the rising edge of the clock we need to send that right away
    }
}

void setup() {
    pinMode(P_MOSI,INPUT);
    pinMode(P_MISO,OUTPUT);
    pinMode(P_CS,INPUT);
    pinMode(CLK,INPUT);
    attachInterrupt(digitalPinToInterrupt(CLK), process, CHANGE);
    attachInterrupt(digitalPinToInterrupt(P_CS), release, RISING);
    Serial.begin(115200);
}

void loop() {
    if(ready){
        noInterrupts();
        ready = false;
        interrupts();
        for(int i = 7;i>= 0;i--){
            Serial.print((shiftRegister >> i) & 1);
        }
        Serial.println();
    }
}
