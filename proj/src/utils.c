#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  if(lsb == NULL) return 1;
  *lsb = (uint8_t) val;

  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  
  if(msb == NULL) return 1;
  val = (val >> 8);
  *msb = (uint8_t) val;
  return 0;
}

int (util_sys_inb)(int port, uint8_t *value) {
  /* To be implemented by the students */
  if ( value == NULL) return 1;
  uint32_t temp;
  int ret = sys_inb(port, &temp);
  *value = (uint8_t) temp;

  return ret;
}
