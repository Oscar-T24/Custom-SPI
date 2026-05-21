A simple example of a daisy chain configuration of one controller device with 1 or more peripherals. 

Because I used Arduino R4 wIFIs, I noticed that the SPI library didn't work properly when using one of these boards as a peripheral (the usual commands to set the board as a peripheral only seem to apply to AVR-based boards). So I had to get down to the bit-level :))

Interesting if you want to learn timing in communication. 