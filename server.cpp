#include <iostream>
#include <winsock2.h>
#include <windows.h>

bool receiveFile(SOCKET cl, const char* filename)
{
  HANDLE out = CreateFileA(
    filename,
    GENERIC_WRITE,
    0,
    nullptr,
    CREATE_NEW,
    FILE_ATTRIBUTE_NORMAL,
    nullptr
  );

  if (out == INVALID_HANDLE_VALUE)
  {
    std::cerr << "CreateFile failed: " << GetLastError() << '\n';
    return false;
  }

  char buffer[65536];
  long long total = 0;

  while (true)
  {
    int n = recv(cl, buffer, sizeof(buffer), 0);

    if (n == SOCKET_ERROR)
    {
      std::cerr << "recv failed: " << WSAGetLastError() << '\n';
      CloseHandle(out);
      return false;
    }

    if (n == 0)
    {
      break;
    }

    DWORD written = 0;

    if (!WriteFile(out, buffer, n, &written, nullptr))
    {
      std::cerr << "WriteFile failed: " << GetLastError() << '\n';
      CloseHandle(out);
      return false;
    }

    if (written != static_cast<DWORD>(n))
    {
      std::cerr << "Incomplete file write\n";
      CloseHandle(out);
      return false;
    }

    total += written;
  }

  CloseHandle(out);

  std::cout << "File received: " << total << " bytes\n";

  return true;
}

int main(int argc, char** argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: server.exe <filename>\n";
    return 1;
  }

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

  if (!receiveFile(cl, argv[1]))
  {
    closesocket(cl);
    closesocket(ht);
    WSACleanup();
    return 1;
  }

  closesocket(cl);
  closesocket(ht);
  WSACleanup();

  return 0;
}
