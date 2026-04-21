#include <cstdio>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <vector>

using namespace std;

int main() {
  bool end_server = true;
  sockaddr_in socket_address;
  socket_address.sin_family = AF_INET;
  socket_address.sin_port = htons(8080);
  socket_address.sin_addr.s_addr = INADDR_ANY;

  int s = socket(AF_INET, SOCK_STREAM, 0);
  cout << "server identifier: " << s << endl;

  // pointer to a sockaddr object ---> type cast to sockaddr pointer not
  // sockaddr_in
  int b = ::bind(s, (struct sockaddr *)&socket_address, sizeof(socket_address));
  cout << "bind status: " << b << endl;

  int l = ::listen(s, 5);
  cout << "listen status: " << l << endl;

  cout << "Server is listening on port 8080...." << endl;
  while (end_server) {

    int client = ::accept(s, NULL, NULL);

    if (fork() == 0) {

      cout << "accept status: " << client << endl;
      cout << "handling client: " << client << endl;
      sleep(10);
      cout << "finsihed handling.." << endl;
      close(client);
    } else {
      close(client);
    }
  }

  return 0;
}
