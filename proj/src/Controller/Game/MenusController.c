#include "MenusController.h"

void MenuInit(){
    draw();
}

void change_video_mode(uint16_t mode) {
  
  if (vg_exit() != 0) {
    printf("Error exiting current video mode\n");
    return;
  }

  if (VG_init(mode) != 0) {
    printf("Error initializing video mode %x\n", mode);
    return;
  }

  setup_sprites(mode);
}

