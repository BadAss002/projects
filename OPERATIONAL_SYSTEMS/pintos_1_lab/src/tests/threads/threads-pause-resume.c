/*
  File for 'threads-pause-resume' task implementation.
*/

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/malloc.h"
#include "threads/thread.h"
#include "devices/timer.h"

void func()
{
  while (1)
  {
    printf("%s, status: %d\n", thread_current()->name, thread_current()->status);
    timer_msleep(1000);
  }
}

void test_threads_pause_resume(void) 
{
  //msg("Not implemented.");
  char name1[16] = "hello";
  char name2[16] = "world";

  tid_t a = thread_create(name1, PRI_DEFAULT, &func, NULL);

  tid_t b = thread_create(name2, PRI_DEFAULT, &func, NULL);

  timer_msleep(4000);

  thread_pause(a);
  msg("thread %s paused", name1);

  timer_msleep(4000);

  thread_resume(a);
  msg("thread %s resumed", name1);

  timer_msleep(4000);
}
