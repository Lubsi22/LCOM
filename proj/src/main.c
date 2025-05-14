#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

<<<<<<< HEAD
#include "game.h"
#include "map.h"
#include "player.h"
#include "libs/Mouse_Keyboard/keyboard.h"
#include "libs/VBE/GPU.h"
=======
#include "include.h"
#include "Controller/Game/GameController.h"

>>>>>>> main

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");
  
    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/proj/trace.txt");
  
    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/proj/output.txt");
  
    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
      return 1;
  
    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();
  
    return 0;
  }


int(proj_main_loop)(){

  int ipc_status;
  message msg;
  int r;

  uint8_t bit_no_timer;
  uint8_t bit_no_keyboard;
  uint8_t bit_no_mouse;

  if (vg_map(VBE_800) != 0)
    return 1;

  if (VG_init(VBE_800) != 0)
    return 1;

  load_map(); // function to draw map (sky + floor)
  init_player(); // init playable character

  if(timer_subscribe_int(&bit_no_timer) != 0) return 1;
  if(keyboard_subscribe_int(&bit_no_keyboard) != 0) return 1;
  if(mouse_subscribe_int(&bit_no_mouse) != 0) return 1;

  gamecontroller_init();

  while( scan_code[0]!= 0x81 ) { /* You may want to use a different condition */
    /* Get a request message. */
    if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE: /* hardware interrupt notification */				
        if (msg.m_notify.interrupts & BIT(bit_no_mouse)) { /* subscribed interrupt */
          update_Mouse();
        }

        if (msg.m_notify.interrupts & BIT(bit_no_keyboard)) { /* subscribed interrupt */
<<<<<<< HEAD
          kbc_ih();
          if (size == 1) {
            handle_player_input(scan_code[0], 0); // no second byte
          }
          else if (size == 2) {
            handle_player_input(scan_code[0], scan_code[1]); // handle E0-prefixed
          }
        }

        if (msg.m_notify.interrupts & BIT(bit_no_timer)) { /* subscribed interrupt */
          vg_draw_rectangle(0, 0, mode_info.XResolution, mode_info.YResolution, SKY_COLOR);
          load_map();
          update_player();
          draw_player();
          swap_buffers();
=======
          update_Keyboard();
        }

        if (msg.m_notify.interrupts & BIT(bit_no_timer)) { /* subscribed interrupt */
          update_Timer();
>>>>>>> main
        }

        break;
      default:
        break; /* no other notifications expected: do nothing */	
      }
    } else { /* received a standard message, not a notification */
    /* no standard messages expected: do nothing */
    }

  }
  
  if(vg_exit() != 0) return 1;

  if(timer_unsubscribe_int() != 0) return 1;
  if(keyboard_unsubscribe_int() != 0) return 1;
  if(mouse_unsubscribe_int() != 0) return 1;

  return 0;
}
