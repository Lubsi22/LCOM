#include "GPU.h"

static char *video_mem; /* Process (virtual) address to which VRAM is mapped */

static unsigned h_res;          /* Horizontal resolution in pixels */
static unsigned v_res;          /* Vertical resolution in pixels */
static unsigned bits_per_pixel; /* Number of VRAM bits per pixel */
static unsigned int vram_size;  /* VRAM's size, but you can use
                        the frame-buffer size, instead */

static uint8_t *frame_buffer; // off-screen buffer added to implement a playable character

int(VG_init)(uint16_t mode) {
  reg86_t r86;

  /* Specify the appropriate register values */

  memset(&r86, 0, sizeof(r86)); /* zero the structure */

  r86.intno = 0x10; /* BIOS video services */
  r86.ah = 0x4F;    /* Set Video Mode function */
  r86.al = 0x02;    /* 80x25 text mode */

  r86.bx = mode | BIT(14);
  /* Make the BIOS call */
  if (sys_int86(&r86) != OK) {
    printf("\tvg_exit(): sys_int86() failed \n");
    return 1;
  }
  return 0;
}

int(vg_map)(uint16_t mode) {

  struct minix_mem_range mr;
  unsigned int vram_base; /* VRAM's physical addresss */
  int r;

  /* Use VBE function 0x01 to initialize vram_base and vram_size */
  memset(&mode_info, 0, sizeof(mode_info));
  if (vbe_get_mode_info(mode, &mode_info) != 0)
    return 1;

  h_res = mode_info.XResolution;
  v_res = mode_info.YResolution;
  bits_per_pixel = (mode_info.BitsPerPixel + 7) / 8;

  vram_base = mode_info.PhysBasePtr;
  vram_size = h_res * v_res * bits_per_pixel;

  frame_buffer = malloc(vram_size);
  if (frame_buffer == NULL) {
    printf("Failed to allocate frame buffer\n");
    return 1;
  }

  /* Allow memory mapping */

  mr.mr_base = (phys_bytes) vram_base;
  mr.mr_limit = mr.mr_base + vram_size;

  if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
    panic("sys_privctl (ADD_MEM) failed: %d\n", r);

  /* Map memory */

  video_mem = vm_map_phys(SELF, (void *) mr.mr_base, vram_size);

  if (video_mem == MAP_FAILED)
    panic("couldn't map video memory");

  return 0;
}

void(VG_clear)() {
  memset(frame_buffer, 0, vram_size);
}

int(vg_draw_sprite)(sprite_t *sprite) {
  for (int y = sprite->position.y; y < sprite->position.y + sprite->height; y++) {
    for (int x = sprite->position.x; x < sprite->position.x + sprite->width; x++) {


      uint8_t *video_map = (uint8_t *) frame_buffer + (y * h_res + x) * bits_per_pixel;

      uint32_t sprite_pos = (sprite->height - 1 - (y - sprite->position.y)) * sprite->width * bits_per_pixel
                        + (x - sprite->position.x) * bits_per_pixel;
      if(bits_per_pixel == 4){
        uint8_t alpha = sprite->video_map[sprite_pos + 3];
        if (alpha == 0)
          continue;
      }
      if (memcpy(video_map, &sprite->video_map[sprite_pos], bits_per_pixel) == NULL)
        return 1;
    }
  }

  return 0;
}

int(vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {

  if (x >= h_res || y >= v_res)
    return 1;

  uint32_t pos = (y * h_res + x) * bits_per_pixel;

  if (memcpy(&frame_buffer[pos], &color, bits_per_pixel) == NULL)
    return 1;

  return 0;
}

int(vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {

  for (unsigned i = 0; i < height; i++) {
    if (vg_draw_hline(x, y + i, width, color) != 0) {
      vg_exit();
      return 1;
    }
  }

  return 0;
}

int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  for (int i = 0; i < len; i++) {
    if (vg_draw_pixel(x + i, y, color) != 0) {
      vg_exit();
      return 1;
    }
  }
  return 0;
}

int(draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {

  xpm_image_t img;
  uint8_t *sprite = xpm_load(xpm, XPM_INDEXED, &img);

  for (int height = 0; height < img.height; height++) {
    for (int width = 0; width < img.width; width++) {
      if (vg_draw_pixel(width + x, height + y, *sprite) != 0)
        return 1;
      sprite++;
    }
  }

  return 0;
}

void swap_buffers() {
  memcpy(video_mem, frame_buffer, h_res * v_res * bits_per_pixel);
}

uint32_t Direct_Color(uint32_t Red, uint32_t Green, uint32_t Blue) {
  return (Red << mode_info.RedFieldPosition) | (Green << mode_info.GreenFieldPosition) | (Blue << mode_info.BlueFieldPosition);
}

uint32_t(Indexed_Color)(uint32_t first, uint8_t step, uint8_t no_retangles, unsigned col, unsigned row) {
  return (first + (row * no_retangles + col) * step) % (1 << bits_per_pixel);
}

uint32_t(Red)(uint32_t first, uint8_t step, unsigned col) {
  return (R(first) + col * step) % (1 << mode_info.RedMaskSize);
}
uint32_t(Green)(uint32_t first, uint8_t step, unsigned row) {
  return (G(first) + row * step) % (1 << mode_info.GreenMaskSize);
}
uint32_t(Blue)(uint32_t first, uint8_t step, unsigned col, unsigned row) {
  return (B(first) + (col + row) * step) % (1 << mode_info.BlueMaskSize);
}

uint32_t(R)(uint32_t first) {
  return ((1 << mode_info.RedMaskSize) - 1) & (first >> mode_info.RedFieldPosition);
}
uint32_t(G)(uint32_t first) {
  return ((1 << mode_info.GreenMaskSize) - 1) & (first >> mode_info.GreenFieldPosition);
}
uint32_t(B)(uint32_t first) {
  return ((1 << mode_info.BlueMaskSize) - 1) & (first >> mode_info.BlueFieldPosition);
}

void vg_draw_sprite_flipped(sprite_t *sprite) {
    uint32_t *data = (uint32_t *)sprite->video_map;

    for (int y = 0; y < sprite->height; y++) {
        for (int x = 0; x < sprite->width; x++) {
            int flipped_x = sprite->width - 1 - x;
            int flipped_y = sprite->height - y;
            uint32_t color = data[flipped_y * sprite->width + flipped_x];

            vg_draw_pixel(sprite->position.x + x, sprite->position.y + y, color);
        }
    }
}

void vg_draw_sprite_unflipped(sprite_t *sprite) {
    uint32_t *data = (uint32_t *)sprite->video_map;

    for (int y = 0; y < sprite->height; y++) {
        for (int x = 0; x < sprite->width; x++) {
            int flipped_x = sprite->width + x -1;
            int flipped_y = sprite->height - y;
            uint32_t color = data[flipped_y * sprite->width + flipped_x];

            vg_draw_pixel(sprite->position.x + x, sprite->position.y + y, color);
        }
    }
}
