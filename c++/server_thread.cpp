#include <arpa/inet.h>
#include <cstdio>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

#define MAX_CONNECTIONS 5
#define NUM_THREADS 5

void *runner(void *args) {
  int id = *(int *)args;

  cout << "Socket_id of client: " << id << endl;

  sleep(20);
  cout << "Socket_id: " << id << " exited" << endl;
  return NULL;
}

int main() {
  int s;
  const int PORT = 8081;
  struct sockaddr_in address;
  fd_set accepted_sockets;

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  socklen_t addrlen = sizeof(address);

  cout << "hello" << endl;

  if ((s = ::socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("timeout while socket creation");
    exit(-1);
  }
  if (::bind(s, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("socket with fd not binded correctly to address");
    exit(-1);
  }
  if (::listen(s, MAX_CONNECTIONS) < 0) {
    perror("socket is listening at port");
    exit(-1);
  }
  cout << "listening on port " << PORT << endl;

  pthread_t threads[NUM_THREADS];
  int i = 0;
  int max = 0;

  while (max < 3) {
    int client = ::accept(s, (struct sockaddr *)&address, &addrlen);
    pthread_create(&threads[i], NULL, runner, &client);
    i++;
    max++;
  }
  cout << "accepting connections exiting waiting for unfinished ones" << endl;
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}
