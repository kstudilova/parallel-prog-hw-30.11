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

  SOCKET cl = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

  if (cl == INVALID_SOCKET)
  {
    std::cerr << "socket failed: " << WSAGetLastError() << '\n';
    WSACleanup();
    return 1;
  }

  sockaddr_in sr = {};
  sr.sin_family = AF_INET;
  sr.sin_port = htons(8080);
  sr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  E = connect(cl, (sockaddr*)&sr, sizeof(sr));

  if (E == SOCKET_ERROR)
  {
    std::cerr << "connect failed: " << WSAGetLastError() << '\n';
    closesocket(cl);
    WSACleanup();
    return 1;
  }

  std::cout << "Connected to server" << '\n';

  closesocket(cl);
  WSACleanup();

  return 0;
}