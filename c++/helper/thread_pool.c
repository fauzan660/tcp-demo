#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_TASKS 256
#define MAX_THREADS 10

typedef struct {
  int a, b;
} Task;

Task taskQueue[NUM_TASKS];
pthread_t threads[MAX_THREADS];
int taskCount = NUM_TASKS;

pthread_mutex_t mutexQueue;
void taskWorker(Task *task) {
  int a = task->a;
  int b = task->b;
  int result = a + b;

  printf("%d + %d = %d \n", a, b, result);
}

void *startThread(void *args) {
  printf("-->THREAD %d CREATED\n", pthread_self());
  while (taskCount > 0) {

    Task t1 = taskQueue[0];
    for (int i = 0; i < taskCount - 1; i++) {
      taskQueue[i] = taskQueue[i + 1];
    }
    taskCount--;
    taskWorker(&t1);
    printf("done by tid: %d \n", pthread_self());
    usleep(500000);
  }
  return NULL;
}

int main(int argc, char *argv[]) {
  int i;

  for (int i = 0; i < NUM_TASKS; i++) {
    Task newTask;
    newTask.a = rand() % 10;
    newTask.b = rand() % 10;
    taskQueue[i] = newTask;
  }
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, startThread, NULL);
  }

  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}
