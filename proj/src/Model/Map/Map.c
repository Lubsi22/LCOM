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
    m->count_trees = 3; 
    m->trees = malloc(m->count_trees * sizeof(*m->trees));
    m->earth = malloc(count * sizeof(*m->earth));

    Position p;
    p.x = mode_info.XResolution / 2;
    p.y= 600;
    bool on_ground = false;

    m->player = new_Player(p, on_ground);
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

    int tree_count = 0;
    m->trees[tree_count++] = new_Tree((Position){.x = 0, .y = mode_info.YResolution - 32*3 - 120}, false );
    m->trees[tree_count++] = new_Tree((Position){.x = mode_info.XResolution - 64, .y = mode_info.YResolution - 32*3 - 120}, false);
    m->trees[tree_count++] = new_Tree((Position){.x = mode_info.XResolution / 2 - 64, .y = mode_info.YResolution - 32*3 - 120}, false );
    return m;
}
void delete_Map(Map *m){
    if (!m) return;
    for(size_t i = 0; i < m->count_trees; ++i){
        delete_Tree(m->trees[i]);
    }

    for(size_t i = 0; i < m->count_earth; ++i){
        delete_Earth(m->earth[i]);
    }
    free(m->earth);
    free(m);
}
