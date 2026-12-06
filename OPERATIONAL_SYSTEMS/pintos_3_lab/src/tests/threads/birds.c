/*
  File for 'birds' task implementation.
*/

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/malloc.h"
#include "threads/thread.h"
#include "threads/synch.h"
#include "devices/timer.h"

#define SLEEPING_TIME 100

struct lock dish;
struct condition mother_dreams;
struct condition starving_chicks;
int food_in_dish;
bool mother_is_sleeping;

static void init(unsigned int dish_size UNUSED)
{
    lock_init(&dish);
    cond_init(&mother_dreams);
    cond_init(&starving_chicks);
    food_in_dish = dish_size;
    mother_is_sleeping = 1;
}

static void bird(unsigned int dish_size UNUSED)
{
    msg("bird created.");

    while (1)
    {
      lock_acquire(&dish);

      if (food_in_dish == 0)
      {
        food_in_dish = dish_size;
        msg("Bird restored food. Current food: %d", food_in_dish);
        cond_broadcast(&starving_chicks, &dish);
      }
      else if (food_in_dish < 0)
      {
        msg("bird died of cringe");
        fail("");
      }

      msg("Bird fell asleep");
      mother_is_sleeping = 1;
      cond_wait(&mother_dreams, &dish);

      lock_release(&dish);
    }
}

static void chick(void* arg)
{
    msg("chick %d created.", (int) arg);

    while (1)
    {
      lock_acquire(&dish);

      if (mother_is_sleeping == 1)
      {
        food_in_dish--;
        msg("Chick %d ate food. Current food: %d", (int)arg, food_in_dish);

        if (food_in_dish == 0)
        {
          mother_is_sleeping = 0;
          cond_signal(&mother_dreams, &dish);
          //msg("Bird woken up");
        }

        msg("Chick %d fell asleep", (int)arg);
        lock_release(&dish);
        timer_sleep(SLEEPING_TIME);
        msg("Chick %d woke up", (int)arg);
      }
      else
      {
        cond_wait(&starving_chicks, &dish);
        lock_release(&dish);
      }
    }
}


void test_birds(unsigned int num_chicks, unsigned int dish_size)
{
  unsigned int i;
  init(dish_size);

  thread_create("bird", PRI_DEFAULT, &bird, dish_size);

  for(i = 0; i < num_chicks; i++)
  {
    char name[32];
    snprintf(name, sizeof(name), "chick_%d", i + 1);
    thread_create(name, PRI_DEFAULT, &chick, (void*) (i+1) );
  }

  timer_msleep(5000);
  pass();    
}
