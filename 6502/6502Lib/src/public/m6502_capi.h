// m6502_capi.h
#pragma once
#include <stdint.h>

#ifdef _WIN32
  #define M6502_API __declspec(dllexport)
#else
  #define M6502_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t pc;
    uint8_t sp;
    uint8_t a;
    uint8_t x;
    uint8_t y;
    uint8_t ps;
    int32_t cycles_left;
} M6502_State;

typedef struct M6502_Handle M6502_Handle;

M6502_API M6502_Handle* m6502_create(void);
M6502_API void m6502_destroy(M6502_Handle* h);
M6502_API void m6502_reset(M6502_Handle* h, uint16_t reset_vector);
M6502_API int32_t m6502_load_mem(M6502_Handle* h, uint16_t addr, const uint8_t* data, int32_t len);
M6502_API uint16_t m6502_load_prg(M6502_Handle* h, const uint8_t* prg, uint32_t num_bytes);
M6502_API int32_t m6502_execute(M6502_Handle* h, int32_t cycles);
M6502_API void m6502_get_state(const M6502_Handle* h, M6502_State* out_state);
M6502_API void m6502_set_state(M6502_Handle* h, const M6502_State* in_state);

#ifdef __cplusplus
}
#endif
