#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <mswsock.h>

bool sendFile(SOCKET cl, const char* filename)
{
  HANDLE in = CreateFileA(
    filename,
    GENERIC_READ,
    FILE_SHARE_READ,
    nullptr,
    OPEN_EXISTING,
    FILE_ATTRIBUTE_NORMAL,
    nullptr
  );

  if (in == INVALID_HANDLE_VALUE)
  {
    std::cerr << "CreateFile failed: " << GetLastError() << '\n';
    return false;
  }

  LARGE_INTEGER size;

  if (!GetFileSizeEx(in, &size))
  {
    std::cerr << "GetFileSizeEx failed: " << GetLastError() << '\n';
    CloseHandle(in);
    return false;
  }

  if (size.QuadPart > 2147483646LL)
  {
    std::cerr << "File is too large\n";
    CloseHandle(in);
    return false;
  }

  if (size.QuadPart != 0 &&
      !TransmitFile(cl, in, 0, 0, nullptr, nullptr, 0))
  {
    std::cerr << "TransmitFile failed: " << WSAGetLastError() << '\n';
    CloseHandle(in);
    return false;
  }

  CloseHandle(in);

  std::cout << "File sent: " << size.QuadPart << " bytes\n";

  return true;
}

int main(int argc, char** argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: client.exe <filename>\n";
    return 1;
  }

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

  if (!sendFile(cl, argv[1]))
  {
    closesocket(cl);
    WSACleanup();
    return 1;
  }

  E = shutdown(cl, SD_SEND);

  if (E == SOCKET_ERROR)
  {
    std::cerr << "shutdown failed: " << WSAGetLastError() << '\n';
    closesocket(cl);
    WSACleanup();
    return 1;
  }

  closesocket(cl);
  WSACleanup();

  return 0;
}