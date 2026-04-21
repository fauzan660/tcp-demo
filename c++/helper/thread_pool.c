#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_TASKS 20
#define MAX_THREADS 10

typedef struct {
  int a, b;
} Task;

Task taskQueue[NUM_TASKS];
pthread_t threads[MAX_THREADS];
int taskCount = 0;
bool finishedTasks = false;

pthread_mutex_t mutexQueue;
pthread_cond_t mutexCond;

void taskWorker(Task *task) {
  int a = task->a;
  int b = task->b;
  int result = a + b;

  printf("%d + %d = %d \n", a, b, result);
  usleep(500000);
}

void submitTask(Task task) {
  pthread_mutex_lock(&mutexQueue);
  taskQueue[taskCount] = task;
  taskCount++;
  pthread_mutex_unlock(&mutexQueue);
  pthread_cond_signal(&mutexCond);
}

void *startThread(void *args) {
  pthread_t tid = pthread_self();
  printf("-->THREAD %d CREATED\n", tid);
  while (true) {
    Task t1;
    if (taskCount == 0 && finishedTasks == true) {
      printf("tid: %d exited \n", tid);
      return NULL;
    }

    pthread_mutex_lock(&mutexQueue);

    while (taskCount == 0) {
      printf("Thread id: %d could not find anything in the queue \n ", tid);
      pthread_cond_wait(&mutexCond, &mutexQueue);
    }

    t1 = taskQueue[0];
    for (int i = 0; i < taskCount - 1; i++) {
      taskQueue[i] = taskQueue[i + 1];
    }
    taskCount--;

    pthread_mutex_unlock(&mutexQueue);
    taskWorker(&t1);
  }
  return NULL;
}

int main(int argc, char *argv[]) {
  int i;
  pthread_mutex_init(&mutexQueue, NULL);
  pthread_cond_init(&mutexCond, NULL);

  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);

  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, startThread, NULL);
  }

  for (int i = 0; i < NUM_TASKS; i++) {
    Task newTask;
    newTask.a = rand() % 100;
    newTask.b = rand() % 100;
    submitTask(newTask);
  }
  finishedTasks = true;
  pthread_cond_broadcast(&mutexCond); // wake all threads
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed =
      (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
  printf("%.3f seconds\n", elapsed);

  pthread_mutex_destroy(&mutexQueue);
  pthread_cond_destroy(&mutexCond);

  return 0;
}
