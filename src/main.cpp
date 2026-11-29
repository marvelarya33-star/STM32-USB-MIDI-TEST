
#include <Arduino.h>
#include <USBComposite.h>

USBMIDI midi;

const uint8_t testNote = 60;

unsigned long lastChange = 0;
bool noteIsOn = false;

void setup() {
    USBComposite.setProductId(0x0031);
    midi.begin();

    while (!USBComposite) {
        delay(5);
    }
}

void loop() {
    unsigned long now = millis();

    if (!noteIsOn && now - lastChange >= 1000) {
        midi.sendNoteOn(0, testNote, 100);
        noteIsOn = true;
        lastChange = now;
    }

    else if (noteIsOn && now - lastChange >= 300) {
        midi.sendNoteOff(0, testNote, 0);
        noteIsOn = false;
        lastChange = now;
    }
}
