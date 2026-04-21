#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
using namespace std;

int main() {
  char data_recv[6];
  const bool data_exchange = true;
  sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(8081);
  server.sin_addr.s_addr = INADDR_ANY;

  int c = ::socket(AF_INET, SOCK_STREAM, 0);
  cout << "client identifier: " << c << endl;

  int con = ::connect(c, (struct sockaddr *)&server, sizeof(server));
  cout << "connect_status: " << con << endl;

  while (data_exchange) {

    int recv = ::recv(c, data_recv, sizeof(data_recv), 0);
    cout << "data_recv: " << data_recv << endl;
    cout << "recv status: " << recv << endl;
  }
  return 0;
}
