/*
  File for 'max-rec-calls' task implementation.
*/

#include <stdio.h>
#include "tests/threads/tests.h"
#include "threads/malloc.h"
#include "threads/thread.h"

static void rec_func(int calls)
{
  int a = 5;
  int b = a + 2;

  printf("rec_func called %d time(s)\n", calls);

  rec_func(calls+1);
}

void test_max_rec_calls(void) 
{
  //msg("Not implemented.");
  char name[16];
  thread_create (name, PRI_DEFAULT, &rec_func, (void*) 1);
}