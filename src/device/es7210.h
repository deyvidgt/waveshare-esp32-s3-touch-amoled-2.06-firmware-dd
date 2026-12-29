#ifndef ES7210_H
#define ES7210_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool es7210_init(uint8_t i2c_addr);
bool es7210_start(uint32_t sample_rate);
void es7210_stop(void);

#ifdef __cplusplus
}
#endif

#endif // ES7210_H
