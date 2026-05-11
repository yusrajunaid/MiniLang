#pragma once
#include <string>
#include <vector>
#include <winsock2.h> // Needed for web communication (Sockets)

using namespace std;

namespace MiniLang {

// The Server class creates a simple web server so you can use the IDE in your browser
class Server {
private:
    int port; // The port number (usually 8080)

    // Helper functions for the web server:
    string decode(string text); // Fixes weird symbols in URLs (like %20 to space)
    void sendResponse(SOCKET s, string content); // Sends HTML code to your browser
    string runCompiler(string code, vector<string> inputs, bool& isWaiting); // Runs the actual compiler
    string getPage(string code, string output, string history, bool waiting); // Generates the HTML for the IDE page
    void handle(SOCKET s); // Handles a single request from the browser

public:
    Server(int p); // Constructor: sets the port
    void start();  // Starts the server loop (keeps it running)
};

} // namespace MiniLang
