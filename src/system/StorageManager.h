#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <Arduino.h>

class StorageManager {
public:
    static bool begin();
    static bool isLittleFsMounted();
    static bool isSdMounted();

private:
    static bool _littleFsMounted;
    static bool _sdMounted;
};

#endif // STORAGE_MANAGER_H
