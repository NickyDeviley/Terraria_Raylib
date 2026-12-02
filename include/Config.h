#ifndef CONFIG_H
#define CONFIG_H

#include <chrono>
#include <stdint.h>

#define NM_WINDOW_WIDTH 1280	// 20
#define NM_WINDOW_HEIGHT 768	// 12
#define NM_FPS 60
#define NM_UPS 120
#define NM_ONE_NANOSECOND 1000000000

#define nanoSec std::chrono::nanoseconds

#define internalMethod static
#define internalVar static

// Terraria Oficial sizes
// Player size: 15x24
// Tiles size : 8x8

// NOTE (Nicky): Alterar para variáveis normais para
// aplicar uma mecânica de zoom posteriormente
// Tamanho de tiles e player
#define NM_TILE_SIZE 8
#define NM_PLAYER_SIZE_X 15
#define NM_PLAYER_SIZE_Y 24
#define NM_SIZE_SCALE 4

// Apelidos para tipos existêntes
using timePoint = std::chrono::high_resolution_clock::time_point;
using duration = std::chrono::high_resolution_clock::duration;

// DELTA TIME do FPS e UPS, eles medem quanto tempo 
// entre um quadro ou atualização de lógica ocorre 
// dentro de um segundo
constexpr nanoSec DELTA_FPS {NM_ONE_NANOSECOND / NM_FPS};
constexpr nanoSec DELTA_UPS {NM_ONE_NANOSECOND / NM_UPS};

// TEMP
#define test01_X 10
#define test01_Y 10
constexpr int8_t testWorldSize01 {test01_X * test01_Y};

#define test02_X 100
#define test02_Y 10
constexpr int16_t testWorldSize02 {test02_X * test02_Y};
// TEMP

#endif