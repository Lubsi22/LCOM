#include "gui.h"

static sprite_t *cursor1 = NULL;
static sprite_t *characterIdle = NULL;
static sprite_t *characterJump = NULL;
static sprite_t *characterWalk[3] = {NULL}; // 3 images
static sprite_t *W_Dirt = NULL;
static sprite_t *Dirt = NULL;
static sprite_t *Sun_Sprite = NULL;
static sprite_t *Moon_Sprite = NULL;
static sprite_t *Cloud_Sprite = NULL;
static sprite_t *Cloud2_Sprite = NULL;
static sprite_t *BgDay = NULL;
static sprite_t *BgNight = NULL;
static sprite_t *BgSet = NULL;
static sprite_t *BgRise = NULL;
static sprite_t *HotbarSprite = NULL;
static sprite_t *Tree_sappling = NULL;
static sprite_t *Tree_Growing = NULL;
static sprite_t *Tree_Adult = NULL;
static sprite_t *menuBackground = NULL;
static sprite_t *pauseBackground = NULL;
static sprite_t *Wood = NULL;
static sprite_t *Number[10] = {NULL};
static sprite_t *Bedrock = NULL;

sprite_t *playButton = NULL;
sprite_t *optionsButton = NULL;
sprite_t *exitButton = NULL;
sprite_t *pauseButton = NULL;

static int walk_frame = 0;
static int frame_counter = 0;
static bool facing_left = false;

void setup_sprites() {
  cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
  get_cursor()->width = cursor1->width;
  get_cursor()->height = cursor1->height;

  cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
  get_cursor()->width = cursor1->width;
  get_cursor()->height = cursor1->height;

  characterIdle = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Idle_32_resized.bmp", 0x14C);
  characterJump = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Jump_32_resized.bmp", 0x14C);
  characterWalk[0] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk0_32_resized.bmp", 0x14C);
  characterWalk[1] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk1_32_resized.bmp", 0x14C);
  characterWalk[2] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Character/Terraria_Walk2_32_resized.bmp", 0x14C);

  menuBackground = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/menu_background/menu_back_32.bmp", 0x14C);
  pauseBackground = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/menu_background/menuPause_32.bmp", 0x14C);

  playButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/play_32.bmp", 0x14C);
  optionsButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/options_32.bmp", 0x14C);
  exitButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/exit_32.bmp", 0x14C);
  pauseButton = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/buttons/pause_32.bmp", 0x14C);

  cursor1 = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/cursor/Cursor_32.bmp", 0x14C);
  get_cursor()->width = cursor1->width;
  get_cursor()->height = cursor1->height;

  Sun_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/sun/sun_32.bmp", 0x14C);
  Moon_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/moon/moon_32.bmp", 0x14C);
  Cloud_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/cloud/cloud_32.bmp", 0x14C);
  Cloud2_Sprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/cloud/cloud2_32.bmp", 0x14C);
  BgDay = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgday/bg-day_32.bmp", 0x14C);
  BgNight = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgnight/bg-night_32.bmp", 0x14C);
  BgSet = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgset/bg-set_32.bmp", 0x14C);
  BgRise = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/background/bgrise/bg-sunrise_32.bmp", 0x14C);

  W_Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/w-grass_32.bmp", 0x14C);
  Dirt = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Dirt/dirt_32.bmp", 0x14C);
  Bedrock = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Bedrock/Stone_32.bmp", 0x14C);

  Tree_sappling = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Tree/Tree_sappling_32.bmp", 0x14C);
  Tree_Growing = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Tree/Tree_32.bmp", 0x14C);
  Tree_Adult = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Tree/Tree_adult_32.bmp", 0x14C);
  HotbarSprite = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Hotbar/Hotbar_32.bmp", 0x14C);

  Wood = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/Map/Wood/Wood_32.bmp", 0x14C);

  Number[0] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/0/0_32.bmp", 0x14C);
  Number[1] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/1/1_32.bmp", 0x14C);
  Number[2] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/2/2_32.bmp", 0x14C);
  Number[3] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/3/3_32.bmp", 0x14C);
  Number[4] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/4/4_32.bmp", 0x14C);
  Number[5] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/5/5_32.bmp", 0x14C);
  Number[6] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/6/6_32.bmp", 0x14C);
  Number[7] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/7/7_32.bmp", 0x14C);
  Number[8] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/8/8_32.bmp", 0x14C);
  Number[9] = bitmap_load("/home/lcom/labs/grupo_2leic05_6/proj/src/assets/numbers/9/9_32.bmp", 0x14C);

  if (menuBackground == NULL) {
    printf("Error loading menuBackground\n");
  }
  if (playButton == NULL) {
    printf("Error loading playButton\n");
  }
  if (optionsButton == NULL) {
    printf("Error loading playButton\n");
  }
  if (exitButton == NULL) {
    printf("Error loading playButton\n");
  }
}

void draw() {
  switch (gamestate) {
    case MENU_STATE:
      draw_menu();
      break;
    case GAME_STATE:
      get_player()->height = characterIdle->height;
      get_player()->width = characterIdle->width;
      draw_game();
      break;

    case OPTIONS_STATE:
      draw_options();
      break;

    case PAUSE_STATE:
      draw_pause();
      break;

    case EXIT_STATE:
      break;
  }

  draw_cursor(get_cursor()->position);
  swap_buffers();
}

void draw_character(Position position) {
  sprite_t *sprite = characterIdle;
  // Player *pl = get_player();

  static Position last_pos = {0, 0};

  // Determine sprite state using position delta
  if (position.y != last_pos.y) {
    sprite = characterJump;
  }
  else if (position.x != last_pos.x) {
    sprite = characterWalk[walk_frame];
  }
  else {
    sprite = characterIdle;
  }

  // Update walk frame if walking on same y-level
  if (position.y == last_pos.y && (left_pressed || right_pressed)) {
    frame_counter++;
    if (frame_counter >= 10) {
      walk_frame = (walk_frame + 1) % 3;
      frame_counter = 0;
    }
  }
  else {
    walk_frame = 0;
    frame_counter = 0;
  }

  // Direction
  if (left_pressed && !right_pressed) {
    facing_left = true;
  }
  else if (right_pressed && !left_pressed) {
    facing_left = false;
  }

  // Set position
  sprite->position = position;

  // Draw (flipped or normal)
  if (facing_left) {
    vg_draw_sprite(sprite);
  }
  else {
    vg_draw_sprite_flipped(sprite);
  }

  // Store current position for next comparison
  last_pos = position;
}

void draw_menu() {
  VG_clear();
  vg_draw_sprite(menuBackground);
  draw_buttons();
}

void draw_game() {
  VG_clear();
  draw_Map();
  draw_hotbar(get_player()->backpack);
  draw_character(get_player()->position);
  draw_pause_button();
}

void draw_pause() {
  VG_clear();
  vg_draw_sprite(pauseBackground);
  draw_pauseMenu_buttons();
}

void draw_options(){
  VG_clear();
  vg_draw_sprite(pauseBackground);
}

void draw_hotbar(Backpack *b) {
  HotbarSprite->position.x = mode_info.XResolution - HotbarSprite->width - 16;
  HotbarSprite->position.y = 8;
  vg_draw_sprite(HotbarSprite);

  for (int i = 0; i < BACKPACK_SIZE; i++) {
    switch (b->slots[i]) {
      case ITEM_EARTH:
        Dirt->position.x = i * 48 + HotbarSprite->position.x + 8;
        Dirt->position.y = HotbarSprite->position.y + 8;
        Number[b->quantity[i]]->position.x = Dirt->position.x + 16;
        Number[b->quantity[i]]->position.y = Dirt->position.y + 16;
        vg_draw_sprite(Dirt);
        vg_draw_sprite(Number[b->quantity[i]]);
        break;
      case ITEM_WOOD:
        Wood->position.x = i * 48 + HotbarSprite->position.x + 8;
        Wood->position.y = HotbarSprite->position.y + 8;
        Number[b->quantity[i]]->position.x = Wood->position.x + 16;
        Number[b->quantity[i]]->position.y = Wood->position.y + 16;
        vg_draw_sprite(Wood);
        vg_draw_sprite(Number[b->quantity[i]]);
        break;
      case ITEM_SAPPLING:
        Tree_sappling->position.x = i * 48 + HotbarSprite->position.x + 8;
        Tree_sappling->position.y = HotbarSprite->position.y + 8;
        Number[b->quantity[i]]->position.x = Tree_sappling->position.x + 16;
        Number[b->quantity[i]]->position.y = Tree_sappling->position.y + 16;
        vg_draw_sprite(Tree_sappling);
        vg_draw_sprite(Number[b->quantity[i]]);
        break;
      default:
        break;
    }
  }
}

void draw_cursor(Position position) {
  cursor1->position = position;
  vg_draw_sprite_clipped(cursor1);
}

void draw_buttons() {

  Position playButtonPosition = {401, 330};
  Position optionsButtonPosition = {401, 460};
  Position exitButtonPosition = {401, 590};
  draw_playButton(playButtonPosition);
  draw_optionsButton(optionsButtonPosition);
  draw_exitButton(exitButtonPosition);
}

void draw_pauseMenu_buttons(){
  Position playButtonPosition = {401, 220};
  Position exitButtonPosition = {401, 350};
  draw_playButton( playButtonPosition);
  draw_exitButton(exitButtonPosition);
}

void draw_playButton(Position position) {
  playButton->position = position;
  vg_draw_sprite(playButton);
}

void draw_optionsButton(Position position) {
  optionsButton->position = position;
  vg_draw_sprite(optionsButton);
}

void draw_Map() {
  MapController *mc = get_MapController();

  switch (bg) {
    case BG_DAY:
      vg_draw_sprite(BgDay);
      break;
    case BG_NIGHT:
      vg_draw_sprite(BgNight);
      break;
    case BG_SET:
      vg_draw_sprite(BgSet);
      break;
    case BG_RISE:
      vg_draw_sprite(BgRise);
      break;
  }

  Sun_Sprite->position = mc->map->sun.position;
  vg_draw_sprite_clipped(Sun_Sprite);
  Moon_Sprite->position = mc->map->moon.position;
  vg_draw_sprite_clipped(Moon_Sprite);
  Cloud_Sprite->position = mc->map->cloud.position;
  vg_draw_sprite_clipped(Cloud_Sprite);

  Cloud2_Sprite->position = mc->map->cloud2.position;
  vg_draw_sprite_clipped(Cloud2_Sprite);

  for (size_t i = 0; i < mc->map->count_elements; i++) {
    Element *e = mc->map->elements[i];
    switch (e->type) {
      case ELEMENT_EARTH:
        if (!e->block_up) {
          W_Dirt->position = e->position;
          vg_draw_sprite(W_Dirt);
        }
        else {
          Dirt->position = e->position;
          vg_draw_sprite(Dirt);
        }
        break;
      case ELEMENT_TREE:
        if (e->block_up) {
          Tree_Growing->position = e->position;
          vg_draw_sprite(Tree_Growing);
        }
        else if (e->data.tree.growth_stage == TREE_SAPPLING) {
          Tree_sappling->position = e->position;
          vg_draw_sprite(Tree_sappling);
        }
        else if (e->data.tree.growth_stage == TREE_MEDIUM) {
          Tree_Growing->position = e->position;
          vg_draw_sprite(Tree_Growing);
        }
        else {
          Tree_Adult->position = e->position;
          vg_draw_sprite(Tree_Adult);
        }
        break;
      case ELEMENT_WOOD:
        Wood->position = e->position;
        vg_draw_sprite(Wood);
        break;
      case ELEMENT_BEDROCK:
        Bedrock->position = e->position;
        vg_draw_sprite(Bedrock);
        break;
      default:
        break;
    }
  }
}

void draw_exitButton(Position position) {
  exitButton->position = position;
  vg_draw_sprite(exitButton);
}


void draw_pause_button() {
  Position position = {20,20};
  pauseButton->position = position;
  vg_draw_sprite(pauseButton);
}
