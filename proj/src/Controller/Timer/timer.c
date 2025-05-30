#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

/**
 * @file timer.c
 * @brief Implements timer configuration, subscription, and interrupt handling using the i8254.
 */

int counter_TIMER = 0;
int hook_id_TIMER = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {

  if(timer > 2 || freq == 0 || freq > TIMER_FREQ) return 1;

  uint8_t controlWord;
  if(timer_get_conf(timer, &controlWord) != 0) return 1;

  controlWord = (controlWord & 0x0F) | TIMER_LSB_MSB;
  uint32_t val = TIMER_FREQ / freq;
  uint8_t lsb, msb;
  if(util_get_LSB(val, &lsb) != 0) return 1;
  if(util_get_MSB(val, &msb) != 0) return 1;
  
  uint8_t cTimer;
  switch (timer)
  {
  case 0:
    cTimer = TIMER_0;
    controlWord = controlWord | TIMER_SEL0;
    break;
  case 1:
    cTimer = TIMER_1;
    controlWord = controlWord | TIMER_SEL1;
    break;
  case 2:
    cTimer = TIMER_2;
    controlWord = controlWord | TIMER_SEL2;
    break;
  default:
    return 1;
  }

  if(sys_outb(TIMER_CTRL, controlWord) != 0) return 1;
  if(sys_outb(cTimer, lsb) != 0) return 1;
  if(sys_outb(cTimer, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {

  *bit_no = hook_id_TIMER;

  if(sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &hook_id_TIMER) != 0) return 1;

  return 0;
}

int (timer_unsubscribe_int)() {
  
  if(sys_irqrmpolicy(&hook_id_TIMER) != 0) return 1;

  return 0;
}

void (timer_int_handler)() {

  counter_TIMER++;

}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  /* To be implemented by the students */
  if(st == NULL || timer > 2) return 1;
  uint8_t readback = (TIMER_RB_CMD | TIMER_RB_COUNT_| TIMER_RB_SEL(timer) );
  if(sys_outb(TIMER_CTRL, readback) != 0) return 1;
  if(util_sys_inb(TIMER_0 + timer,st)) return 1;

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
  
  union timer_status_field_val val;
  
  switch (field)
  {
  case tsf_all:
    val.byte = st;
    break;
  case tsf_initial:{
    enum timer_init LSB_MSB;
    uint8_t Mode = (st >> 4) & 0x03;
    LSB_MSB = Mode;
    val.in_mode = LSB_MSB;
    break;}
  case tsf_mode:{
    uint8_t Mode = (st >> 1) & 0x07;
    if(Mode == 7) val.count_mode = 3;
    else if(Mode == 6) val.count_mode = 2;
    else val.count_mode = Mode;
    break;}
  case tsf_base:
    val.bcd = st & 0x01;
    break;
  default:
    return 1;
    break;
  }
  timer_print_config(timer, field, val);
  return 0;
}
