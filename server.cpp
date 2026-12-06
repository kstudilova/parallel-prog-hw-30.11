#include <iostream>
#include <winsock2.h>
#include <windows.h>

int main()
{
  WSADATA wsa;
  int E = WSAStartup(MAKEWORD(2, 2), &wsa);

  if (E != 0)
  {
    std::cerr << "WSAStartup failed: " << E << '\n';
    return 1;
  }

  SOCKET ht = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

  if (ht == INVALID_SOCKET)
  {
    std::cerr << "socket failed: " << WSAGetLastError() << '\n';
    WSACleanup();
    return 1;
  }

  sockaddr_in sr = {};
  sr.sin_family = AF_INET;
  sr.sin_port = htons(8080);
  sr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  E = bind(ht, (sockaddr*)&sr, sizeof(sr));

  if (E == SOCKET_ERROR)
  {
    std::cerr << "bind failed: " << WSAGetLastError() << '\n';
    closesocket(ht);
    WSACleanup();
    return 1;
  }

  E = listen(ht, 100);

  if (E == SOCKET_ERROR)
  {
    std::cerr << "listen failed: " << WSAGetLastError() << '\n';
    closesocket(ht);
    WSACleanup();
    return 1;
  }

  std::cout << "Waiting for connection..." << '\n';

  SOCKET cl = accept(ht, nullptr, nullptr);

  if (cl == INVALID_SOCKET)
  {
    std::cerr << "accept failed: " << WSAGetLastError() << '\n';
    closesocket(ht);
    WSACleanup();
    return 1;
  }

  std::cout << "Client connected" << '\n';

  closesocket(cl);
  closesocket(ht);
  WSACleanup();

  return 0;
}
