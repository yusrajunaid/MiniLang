#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <winsock2.h> // Windows Sockets

#pragma comment(lib, "ws2_32.lib") // Link with WinSock Library

using namespace std;

// ==========================================
// SIMPLIFIED INTERPRETER LOGIC (Integrated)
// ==========================================
class Interpreter {
public:
    string process(string code) {
        // Very simplified: just looks for 'show "text"'
        stringstream ss(code);
        string line;
        string result = "";
        
        while (getline(ss, line)) {
            if (line.find("show") != string::npos) {
                size_t first = line.find("\"");
                size_t last = line.find_last_of("\"");
                if (first != string::npos && last != string::npos) {
                    result += line.substr(first + 1, last - first - 1) + "\n";
                }
            }
        }
        return result.empty() ? "No output." : result;
    }
};

// ==========================================
// SIMPLE OOP SERVER CLASS
// ==========================================
class MiniLangServer {
private:
    int port;
    SOCKET serverSocket;
    Interpreter interpreter;

public:
    MiniLangServer(int p) : port(p) {}

    void start() {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);

        serverSocket = socket(AF_INET, SOCK_STREAM, 0);
        
        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);

        bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
        listen(serverSocket, 3);

        cout << "MiniLang IDE Server started on http://localhost:" << port << endl;

        while (true) {
            SOCKET clientSocket = accept(serverSocket, NULL, NULL);
            handleClient(clientSocket);
        }
    }

    void handleClient(SOCKET client) {
        char buffer[4096] = {0};
        recv(client, buffer, 4096, 0);
        string request(buffer);

        if (request.find("GET / ") != string::npos) {
            serveFile(client, "index.html", "text/html");
        } 
        else if (request.find("POST /run") != string::npos) {
            // Extract body (very simple extraction)
            size_t bodyPos = request.find("\r\n\r\n");
            string code = (bodyPos != string::npos) ? request.substr(bodyPos + 4) : "";
            
            string output = interpreter.process(code);
            
            string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n" + output;
            send(client, response.c_str(), response.length(), 0);
        }

        closesocket(client);
    }

    void serveFile(SOCKET client, string filename, string contentType) {
        ifstream file(filename);
        if (file.is_open()) {
            stringstream ss;
            ss << file.rdbuf();
            string content = ss.str();
            string response = "HTTP/1.1 200 OK\r\nContent-Type: " + contentType + "\r\n\r\n" + content;
            send(client, response.c_str(), response.length(), 0);
        }
    }
};

int main() {
    MiniLangServer server(8080);
    server.start();
    return 0;
}
