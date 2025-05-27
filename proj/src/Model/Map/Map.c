<<<<<<< HEAD
#include "src/Model/Map/Map.h"

int Number_block(){
    
    int n = 3*(mode_info.XResolution/32);

    return n;
}

Map *new_Map(void){
    int count = Number_block();
    Map *m = malloc(sizeof(*m)+ count*sizeof(*m->earth));

    if( m == NULL){
        return NULL;
    }
    m->count_earth = count;
    m->sun = *new_Sun((Position){.x = mode_info.XResolution - 120, .y = 600}, 120, 121);
    m->moon = *new_Moon((Position){.x = 0, .y = 0}, 130, 130);
    m->cloud = *new_Cloud((Position){.x = 0, .y = 0}, 220, 105);
    int idx = 0;
    for(int y = mode_info.YResolution - 32; y >= mode_info.YResolution - 32*3;y -= 32){
        for(int x = 0; x < mode_info.XResolution ; x+= 32 ){
            Position p = {.x = x, .y = y};
            m->earth[idx++] = new_Earth(p, 32, 32, false);
        }
    }


    return m;
}
void delete_Map(Map *m){
    free(m);
}
=======
#include "src/Model/Map/Map.h"

int Number_block(){
    
    int n = 3*(mode_info.XResolution/32);

    return n;
}

Map *new_Map(void){
    int count = Number_block();
    Map *m = malloc(sizeof(*m));

    if( m == NULL){
        return NULL;
    }
    m->count_earth = count;
    m->earth = malloc(count * sizeof(*m->earth));
    if (!m->earth){
        free(m);
        return NULL;
    }
    int idx = 0;
    for(int y = mode_info.YResolution - 32; y >= mode_info.YResolution - 32*3;y -= 32){
        for(int x = 0; x < mode_info.XResolution ; x+= 32 ){
            Position p = {.x = x, .y = y};
            m->earth[idx++] = new_Earth(p, 32, 32, false);
        }
    }


    return m;
}
void delete_Map(Map *m){
    if (!m) return;
    for(size_t i = 0; i < m->count_earth; ++i){
        delete_Earth(m->earth[i]);
    }
    free(m->earth);
    free(m);
}
>>>>>>> main
