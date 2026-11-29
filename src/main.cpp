
#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"

unsigned long lastTime = 0;
bool notePlaying = false;

void setup() {
    MidiUSB.available();

    USB_Begin();

    while (!USB_Running()) {
        delay(5);
    }
}

void loop() {
    unsigned long now = millis();

    if (!notePlaying && now - lastTime >= 1000) {
        midiEventPacket_t noteOn = {
            0x09, 0x90, 60, 100
        };

        MidiUSB.sendMIDI(noteOn);
        MidiUSB.flush();

        notePlaying = true;
        lastTime = now;
    }

    if (notePlaying && now - lastTime >= 300) {
        midiEventPacket_t noteOff = {
            0x08, 0x80, 60, 0
        };

        MidiUSB.sendMIDI(noteOff);
        MidiUSB.flush();

        notePlaying = false;
        lastTime = now;
    }
}
