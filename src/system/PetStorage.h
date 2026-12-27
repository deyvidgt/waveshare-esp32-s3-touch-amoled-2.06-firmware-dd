#ifndef PET_STORAGE_H
#define PET_STORAGE_H

#include <Arduino.h>

class PetStorage {
public:
    PetStorage();
    bool savePetState(uint8_t hunger, uint8_t happiness, uint8_t energy, uint32_t lastTimestamp);
};

#endif // PET_STORAGE_H
