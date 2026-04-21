#include <arpa/inet.h>
#include <cstdio>
#include <cstring>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

#define MAX_CONNECTIONS 5
int main() {
  int s;
  const int PORT = 8081;
  struct sockaddr_in address;
  fd_set accepted_sockets;

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  cout << "hello" << endl;

  if ((s = ::socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("timeout while socket creation");
    exit(-1);
  }
  if (::bind(s, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("socket with fd not binded correctly to address");
    exit(-1);
  }
  if (fcntl(s, F_SETFL, O_NONBLOCK) < 0) {
    perror("making socket non blocking failed!!");
    exit(-1);
  }

  if (::listen(s, MAX_CONNECTIONS) < 0) {
    perror("socket is listening at port");
    exit(-1);
  }

  FD_ZERO(&accepted_sockets);
  int max_fd;
  int address_len = sizeof(address);

  cout << "listening on port " << PORT << endl;
  while (1) {

    while (true) {

      int client =
          accept(s, (struct sockaddr *)&address, (socklen_t *)&address_len);
      cout << client << endl;

      if (client > 0) {
        cout << "client with fd: " << client << " is connected" << endl;
        sleep(20);
      }
      FD_SET(client, &accepted_sockets);
      cout << "client " << client << "admitted to accepted file sockets set "
           << endl;
      max_fd = client;
    };

    while (1) {
      select(max_fd + 1, &accepted_sockets, NULL, NULL, NULL);

      for (int i = 0; i <= max_fd; i++) {
        if (FD_ISSET(i, &accepted_sockets)) {
          if (i == s) {
            char data_recieved[6];
            int recv = ::recv(s, data_recieved, sizeof(data_recieved), 0);
            cout << "Data recieved from clients " << data_recieved << endl;
            cout << "recieve status " << recv << endl;

          } else {
            char message[6] = "Hello";
            int bytes_sent = send(s, message, strlen(message), 0);
            if (bytes_sent < 0) {
              perror("send failed");
            }
            cout << "Number of bytes sent " << bytes_sent << endl;

            close(i);
          }
        }
      }
    }
  }
  // Simulate some non-blocking work (e.g., checking timers, other tasks)
  usleep(1000); // Sleep briefly to avoid busy-waiting

  return 0;
}
