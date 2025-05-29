#include "MapController.h"
#include <math.h>

#define PI 3.14159265
#define RADIUS ((mode_info.XResolution / 2)+(mode_info.XResolution/12))
#define CENTER_X ((mode_info.XResolution / 2)- 65)
#define CENTER_Y (mode_info.YResolution -( mode_info.YResolution / 10))
#define CLOUD_WIDTH 220
#define CLOUD2_WIDTH 104

BG bg = BG_RISE;

static bool CollisionTop(Position p, int16_t Pw, int16_t Ph, Position o, int16_t Ow, int16_t Oh){
    if(p.y == o.y + Oh) {
        if (p.x < o.x + Ow && p.x + Pw > o.x) {
            return true;
        }
    }

    return false;
}

void MapInit(){
    mc = new_MapController();
    check_up(mc);
}

MapController *get_MapController(){
    return mc;
}

MapController *new_MapController(void){
    MapController *mc = malloc(sizeof(*mc));
    if( mc == NULL){
        return NULL;
    }

    mc->map = new_Map();
    return mc;
}
void delete_MapController(){
    delete_Map(mc->map);
    free(mc);
}

void add(MapController *mc, Earth *e){
    size_t last = mc->map->count_earth;
    mc->map->count_earth++;
    mc->map->earth = realloc(mc->map->earth , last*sizeof(*mc->map->earth));
    mc->map->earth[last] = e;
}

void delete(MapController *mc, size_t idx){
    delete_Earth(mc->map->earth[idx]);
    size_t last = mc->map->count_earth;
    for (size_t j = idx; j < last - 1; ++j) {
      mc->map->earth[j] = mc->map->earth[j + 1];
    }
    mc->map->earth[last - 1] = NULL;

    mc->map->count_earth--;
}

void check_up(MapController *mc){
    size_t count = mc->map->count_earth;

    for(size_t i = 0; i< count; i++){
        mc->map->earth[i]->block_up = false;
    }


    for(size_t i = 0; i< count -1; i++){
        Earth *e1 = mc->map->earth[i];

        for(size_t j = 0; j< count ; j++ ){
            if(j!= i){
                Earth *e2 = mc->map->earth[j];
                if(CollisionTop(e1->position, e1->width, e1->height, e2->position, e2->width, e2->height)){
                    e1->block_up = true;
                }
            }
        }
    }
}

void update_map(){
    static int Hours = 0;
    static int cloud_direction = 1; // 1 for right, -1 for left
    static int cloud2_direction = -1; // 1 for right, -1 for left
    static int cloud_speed = 20;
    static int cloud2_speed = 20;
    float angle = (2 * PI * Hours) / 480.0; // 480 steps para um ciclo completo

    mc->map->sun.position.x = CENTER_X - RADIUS * cos(angle);
    mc->map->sun.position.y = CENTER_Y - RADIUS * sin(angle);

    mc->map->moon.position.x = CENTER_X - RADIUS * cos(angle + PI);
    mc->map->moon.position.y = CENTER_Y - RADIUS * sin(angle + PI);

    mc->map->cloud.position.x += cloud_speed * cloud_direction;
    mc->map->cloud2.position.x += cloud2_speed * cloud2_direction;
    // Inverter direção ao bater nas bordas
    if (mc->map->cloud.position.x <= 0 || mc->map->cloud.position.x + CLOUD_WIDTH >= mode_info.XResolution) {
        cloud_direction *= -1;
    }
    if (mc->map->cloud2.position.x <= 0 || mc->map->cloud2.position.x + CLOUD2_WIDTH >= mode_info.XResolution) {
        cloud2_direction *= -1;
    }

    Hours++;
    if (Hours<40){
        bg= BG_RISE;
    }
    else if (Hours<220){
        bg=BG_DAY;
    }
    else if (Hours<260){
        bg=BG_SET;
    }
    else if (Hours<480){
        bg=BG_NIGHT;
    }
    if(Hours >= 480) Hours = 0;
}
