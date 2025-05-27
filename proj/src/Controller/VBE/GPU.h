#ifndef _LCOM_GPU_H_
#define _LCOM_GPU_H_

#include <lcom/lcf.h>
#include <minix/sysutil.h>
#include <stdint.h>
#include "src/Model/Elements/Sprite.h"

vbe_mode_info_t mode_info;

int (VG_init)(uint16_t mode);
int (vg_map)(uint16_t mode);
void(VG_clear)();
int(vg_draw_sprite)(sprite_t *sprite);
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);
int (vg_draw_rectangle) (uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y);
void swap_buffers();
uint32_t (Direct_Color) (uint32_t Red, uint32_t Green, uint32_t Blue);
uint32_t (Indexed_Color) (uint32_t first, uint8_t step, uint8_t no_retangles, unsigned col, unsigned row);
uint32_t (Red)(uint32_t first, uint8_t step, unsigned col);
uint32_t (Green)(uint32_t first, uint8_t step, unsigned row);
uint32_t (Blue)(uint32_t first, uint8_t step, unsigned col, unsigned row);
uint32_t (R)(uint32_t first);
uint32_t (G)(uint32_t first);
uint32_t (B)(uint32_t first);
void vg_draw_sprite_flipped(sprite_t *sprite);
void vg_draw_sprite_unflipped(sprite_t *sprite);

#endif
