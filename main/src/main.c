#include "engine.h"

#include "songs/all_night_long.h"
#include "songs/aria_math.h"
#include "songs/axelf.h"
#include "songs/bohemian_rhapsody.h"
#include "songs/dont_look_back_in_anger.h"
#include "songs/fade.h"
#include "songs/final_countdown.h"
#include "songs/free_bird.h"
#include "songs/golden.h"
#include "songs/highway_to_hell.h"
#include "songs/hotel_california.h"
#include "songs/its_my_life.h"
#include "songs/jump.h"
#include "songs/mayday.h"
#include "songs/megalovania.h"
#include "songs/mission_impossible.h"
#include "songs/never_gonna_give_you_up.h"
#include "songs/sharp_dressed_man.h"
#include "songs/stairway_to_heaven.h"
#include "songs/still_alive.h"
#include "songs/super_mario_bros.h"
#include "songs/sweden.h"
#include "songs/take_on_me.h"
#include "songs/tetris.h"
#include "songs/the_real_slim_shady.h"
#include "songs/through_the_fire_and_flames.h"
#include "songs/toccata_and_fugue.h"
#include "songs/what_ive_done.h"
#include "songs/where_is_my_mind.h"

#include <stdio.h>

#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>

typedef struct __playlist_entry playlist_entry_t;

struct __playlist_entry {
  const char *name;
  const track_data_t *tracks;
  const size_t track_count;
};

const playlist_entry_t PLAYLIST[] = {
    {"all_night_long", all_night_long_data,
     sizeof(all_night_long_data) / sizeof(track_data_t)},
    {"aria_math", aria_math_data,
     sizeof(aria_math_data) / sizeof(track_data_t)},
    {"axelf", axelf_data, sizeof(axelf_data) / sizeof(track_data_t)},
    {"bohemian_rhapsody", bohemian_rhapsody_data,
     sizeof(bohemian_rhapsody_data) / sizeof(track_data_t)},
    {"dont_look_back_in_anger", dont_look_back_in_anger_data,
     sizeof(dont_look_back_in_anger_data) / sizeof(track_data_t)},
    {"fade", fade_data, sizeof(fade_data) / sizeof(track_data_t)},
    {"final_countdown", final_countdown_data,
     sizeof(final_countdown_data) / sizeof(track_data_t)},
    {"free_bird", free_bird_data,
     sizeof(free_bird_data) / sizeof(track_data_t)},
    {"golden", golden_data, sizeof(golden_data) / sizeof(track_data_t)},
    {"highway_to_hell", highway_to_hell_data,
     sizeof(highway_to_hell_data) / sizeof(track_data_t)},
    {"hotel_california", hotel_california_data,
     sizeof(hotel_california_data) / sizeof(track_data_t)},
    {"its_my_life", its_my_life_data,
     sizeof(its_my_life_data) / sizeof(track_data_t)},
    {"jump", jump_data, sizeof(jump_data) / sizeof(track_data_t)},
    {"mayday", mayday_data, sizeof(mayday_data) / sizeof(track_data_t)},
    {"megalovania", megalovania_data,
     sizeof(megalovania_data) / sizeof(track_data_t)},
    {"mission_impossible", mission_impossible_data,
     sizeof(mission_impossible_data) / sizeof(track_data_t)},
    {"never_gonna_give_you_up", never_gonna_give_you_up_data,
     sizeof(never_gonna_give_you_up_data) / sizeof(track_data_t)},
    {"sharp_dressed_man", sharp_dressed_man_data,
     sizeof(sharp_dressed_man_data) / sizeof(track_data_t)},
    {"stairway_to_heaven", stairway_to_heaven_data,
     sizeof(stairway_to_heaven_data) / sizeof(track_data_t)},
    {"still_alive", still_alive_data,
     sizeof(still_alive_data) / sizeof(track_data_t)},
    {"super_mario_bros", super_mario_bros_data,
     sizeof(super_mario_bros_data) / sizeof(track_data_t)},
    {"sweden", sweden_data, sizeof(sweden_data) / sizeof(track_data_t)},
    {"take_on_me", take_on_me_data,
     sizeof(take_on_me_data) / sizeof(track_data_t)},
    {"tetris", tetris_data, sizeof(tetris_data) / sizeof(track_data_t)},
    {"the_real_slim_shady", the_real_slim_shady_data,
     sizeof(the_real_slim_shady_data) / sizeof(track_data_t)},
    {"through_the_fire_and_flames", through_the_fire_and_flames_data,
     sizeof(through_the_fire_and_flames_data) / sizeof(track_data_t)},
    {"toccata_and_fugue", toccata_and_fugue_data,
     sizeof(toccata_and_fugue_data) / sizeof(track_data_t)},
    {"what_ive_done", what_ive_done_data,
     sizeof(what_ive_done_data) / sizeof(track_data_t)},
    {"where_is_my_mind", where_is_my_mind_data,
     sizeof(where_is_my_mind_data) / sizeof(track_data_t)},
};

const envelope_data_t ENVELOPES[] = {
    // piano
    {
        .program_from = 0,
        .program_to = 16,

        .attack = 5,
        .decay = 40,
        .sustain = 400,
        .release = 80,
    },
    // organ
    {
        .program_from = 16,
        .program_to = 24,

        .attack = 10,
        .decay = 0,
        .sustain = 1000,
        .release = 40,
    },
    // guitar
    {
        .program_from = 24,
        .program_to = 32,

        .attack = 5,
        .decay = 60,
        .sustain = 300,
        .release = 120,
    },
    // bass
    {
        .program_from = 32,
        .program_to = 40,

        .attack = 8,
        .decay = 70,
        .sustain = 500,
        .release = 120,
    },
    // strings
    {
        .program_from = 40,
        .program_to = 48,

        .attack = 120,
        .decay = 0,
        .sustain = 1000,
        .release = 200,
    },
    // choir
    {
        .program_from = 48,
        .program_to = 56,

        .attack = 60,
        .decay = 40,
        .sustain = 800,
        .release = 150,
    },
    // brass
    {
        .program_from = 56,
        .program_to = 64,

        .attack = 20,
        .decay = 80,
        .sustain = 700,
        .release = 120,
    },
    // reeds
    {
        .program_from = 64,
        .program_to = 72,

        .attack = 25,
        .decay = 60,
        .sustain = 700,
        .release = 120,
    },
    // flutes
    {
        .program_from = 72,
        .program_to = 80,

        .attack = 40,
        .decay = 20,
        .sustain = 900,
        .release = 120,
    },
    // synth leads
    {
        .program_from = 80,
        .program_to = 88,

        .attack = 5,
        .decay = 30,
        .sustain = 800,
        .release = 60,
    },
    // synth pads
    {
        .program_from = 88,
        .program_to = 96,

        .attack = 180,
        .decay = 0,
        .sustain = 1000,
        .release = 300,
    },
    // synth effects
    {
        .program_from = 96,
        .program_to = 104,

        .attack = 120,
        .decay = 40,
        .sustain = 700,
        .release = 200,
    },
    // ethnic
    {
        .program_from = 104,
        .program_to = 112,

        .attack = 10,
        .decay = 80,
        .sustain = 500,
        .release = 150,
    },
    // drums
    // {
    //     .program_from = 112,
    //     .program_to = 120,
    //
    //     .attack = 2,
    //     .decay = 120,
    //     .sustain = 0,
    //     .release = 0,
    // },
    // effects
    // {
    //     .program_from = 120,
    //     .program_to = 128,
    //
    //     .attack = 5,
    //     .decay = 200,
    //     .sustain = 0,
    //     .release = 0,
    // },
};

const int PINS[] = {0, 1, 2, 3};

#define BUTTON_PIN GPIO_NUM_9

static void button_init() {
  gpio_config_t config = {
      .pin_bit_mask = 1ULL << BUTTON_PIN,
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };

  gpio_config(&config);
}

static bool button_pressed() {
  static int last_state = 1;
  static TickType_t last_change = 0;

  int state = gpio_get_level(BUTTON_PIN);
  TickType_t now = xTaskGetTickCount();

  if (state != last_state) {
    last_state = state;
    last_change = now;
  }

  if (state == 0 && (now - last_change) >= pdMS_TO_TICKS(30)) {
    while (gpio_get_level(BUTTON_PIN) == 0) {
      vTaskDelay(pdMS_TO_TICKS(10));
    }

    return true;
  }

  return false;
}

void app_main(void) {

  engine_t engine;

  button_init();

  for (size_t i = 0; i < sizeof(PLAYLIST) / sizeof(playlist_entry_t); ++i) {
    const playlist_entry_t *entry = PLAYLIST + i;

    engine_init(

        &engine,

        ENVELOPES, sizeof(ENVELOPES) / sizeof(envelope_data_t),

        entry->tracks, entry->track_count,

        PINS, sizeof(PINS) / sizeof(int)

    );

    printf("starting playback of '%s'\n", entry->name);

    for (;;) {
      if (button_pressed())
        break;
      if (engine_spin(&engine))
        break;
      vTaskDelay(1);
    }

    printf("playback finished.\n");

    engine_terminate(&engine);
  }
}
