#include "Server.h"
#include "../Core/Lexer.h"
#include "../Core/Parser.h"
#include "../Core/Interpreter.h"
#include <iostream>
#include <sstream>

#pragma comment(lib, "Ws2_32.lib") // Tell Windows we need the network library

namespace MiniLang {

Server::Server(int p) { this->port = p; }

// URL Decoder: Turns symbols like %20 back into spaces
string Server::decode(string text) {
    string res = "";
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '%' && i + 2 < (int)text.length()) {
            int val; sscanf(text.substr(i + 1, 2).c_str(), "%x", &val);
            res += (char)val; i += 2;
        } else if (text[i] == '+') res += ' '; else res += text[i];
    }
    return res;
}

// Sends the final HTML page to your web browser
void Server::sendResponse(SOCKET s, string content) {
    string header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " + to_string(content.length()) + "\r\n\r\n";
    send(s, header.c_str(), (int)header.length(), 0);
    send(s, content.c_str(), (int)content.length(), 0);
}

// The core function: Takes code from the browser and runs the compiler
string Server::runCompiler(string code, vector<string> inputs, bool& isWaiting) {
    if (code == "") return "No code written.";
    
    try {
        // 1. Lexer: Scan words
        Lexer lexer(code);
        vector<Token> tokens = lexer.scanTokens();
        
        cout << "Tokens Scanned: " << tokens.size() << endl;
        for (Token& t : tokens) {
            cout << "  [" << (int)t.getType() << "] " << t.getLexeme() << endl;
        }
        
        // 2. Parser: Build the Tree
        Parser parser(tokens);
        vector<Statement*> ast = parser.parse();
        
        // 3. Interpreter: Run the Tree
        Interpreter interpreter;
        interpreter.setInputs(inputs);
        interpreter.interpret(ast);
        
        isWaiting = interpreter.isWaiting(); // Check if we paused for input
        string output = interpreter.getOutput();
        return output == "" ? (isWaiting ? "Waiting for input..." : "Execution finished.") : output;
    } catch (const exception& e) {
        return string("CRASH ERROR: ") + e.what();
    } catch (...) {
        return "CRASH ERROR: Unknown error occurred in compiler.";
    }
}

// Generates the HTML for the IDE page
string Server::getPage(string code, string output, string history, bool waiting) {
    string inputUI = "";
    if (waiting) {
        // Put input field directly inside/under the console output
        inputUI = "<div class='terminal-prompt'>&gt; <input name='next_input' id='cli' autofocus autocomplete='off'></div>";
    }
    
    auto encodeHtml = [](string s) {
        string res = "";
        for (char c : s) {
            if (c == '<') res += "&lt;";
            else if (c == '>') res += "&gt;";
            else if (c == '&') res += "&amp;";
            else if (c == '"') res += "&quot;";
            else if (c == '\'') res += "&#39;";
            else res += c;
        }
        return res;
    };

    return "<!DOCTYPE html><html><head><title>MiniLang Studio</title><meta charset='UTF-8'><style>"
           "body{background:#0d1117;color:#c9d1d9;padding:40px;font-family:-apple-system,BlinkMacSystemFont,\"Segoe UI\",Helvetica,Arial,sans-serif;line-height:1.5;}"
           "h1{color:#f0f6fc;margin-bottom:30px;font-size:32px;} h1 span{color:#58a6ff;}"
           "textarea{width:100%;height:300px;background:#161b22;color:#e6edf3;padding:15px;border:1px solid #30363d;border-radius:6px;font-family:\"SFMono-Regular\",Consolas,\"Liberation Mono\",Menlo,monospace;font-size:14px;box-sizing:border-box;outline:none;margin-bottom:20px;}"
           "textarea:focus{border-color:#58a6ff;}"
           ".console-container{background:#010409;border:1px solid #30363d;border-radius:6px;overflow:hidden;}"
           ".console{color:#7ee787;padding:20px 20px 5px 20px;white-space:pre-wrap;font-family:\"SFMono-Regular\",Consolas,monospace;font-size:15px;max-height:400px;overflow-y:auto;}"
           ".terminal-prompt{background:#010409;padding:0 20px 20px 20px;color:#7ee787;font-family:monospace;font-size:18px;display:flex;align-items:center;}"
           ".terminal-prompt input{background:transparent;border:none;color:#f0f6fc;font-family:monospace;font-size:18px;outline:none;flex:1;margin-left:10px;}"
           "button.run{background:#238636;color:white;padding:12px 24px;border:none;border-radius:6px;font-weight:bold;cursor:pointer;margin-bottom:30px;font-size:16px;transition:0.2s;}"
           "button.run:hover{background:#2ea043;}"
           "h3{color:#8b949e;font-size:18px;margin-bottom:10px;}"
           "</style></head><body><h1>MiniLang <span>STUDIO</span></h1>"
           "<form method='POST' action='/run' id='mainForm'>"
           "<h3>Code Editor:</h3><textarea name='code' id='codeArea'>" + encodeHtml(code) + "</textarea>"
           "<input type='hidden' name='history' value='" + encodeHtml(history) + "'>"
           "<br><button type='submit' name='action' value='run' class='run'>RUN / RESTART SYSTEM</button>"
           "<h3>Terminal Output:</h3><div class='console-container'><div class='console' id='console'>" + encodeHtml(output) + "</div>" + inputUI + "</div>"
           "<input type='submit' style='display:none;'></form>" // Hidden submit for Enter key
           "<script>"
           "const c=document.getElementById('console'); c.scrollTop=c.scrollHeight;"
           "const cli=document.getElementById('cli');"
           "if(cli){"
           "  cli.addEventListener('keydown',(e)=>{if(e.key==='Enter'){e.preventDefault();document.getElementById('mainForm').submit();}});"
           "  cli.focus();"
           "}"
           "document.addEventListener('click',()=>cli?.focus());"
           "</script></body></html>";
}

// Handles a single connection from a browser
void Server::handle(SOCKET s) {
    try {
        char buf[16384]; // Larger buffer
        int len = recv(s, buf, 16384, 0); 
        if (len <= 0) { closesocket(s); return; }
        string request(buf, len);

        // Find Content-Length if it exists
        int bodyStart = (int)request.find("\r\n\r\n") + 4;
        string body = (bodyStart < (int)request.length()) ? request.substr(bodyStart) : "";
        
        size_t clPos = request.find("Content-Length: ");
        if (clPos != string::npos) {
            int expectedLen = stoi(request.substr(clPos + 16, request.find("\r\n", clPos) - (clPos + 16)));
            // Keep reading until we have the full body
            while ((int)body.length() < expectedLen) {
                int nextLen = recv(s, buf, 16384, 0);
                if (nextLen <= 0) break;
                body += string(buf, nextLen);
            }
        }

        if (request.find("POST") != string::npos) {
            cout << "POST Body Length: " << body.length() << endl;
            
            auto find = [&](string key) {
                string search = key + "=";
                int p = (int)body.find(search); if (p == -1) return string("");
                int start = p + (int)search.length(); 
                int end = (int)body.find('&', start);
                if (end == -1) end = (int)body.length(); 
                return decode(body.substr(start, end - start));
            };
            
            string code = find("code"), history = find("history"), next = find("next_input");
            if (find("action") == "run") { cout << "Action: RUN/RESTART" << endl; history = ""; }
            else if (next != "") { 
                if (history != "") history += ","; 
                history += next; 
            } 
            
            vector<string> in; stringstream ss(history); string t; while (getline(ss, t, ',')) if (t != "") in.push_back(t);
            bool wait = false; string out = runCompiler(code, in, wait);
            sendResponse(s, getPage(code, out, history, wait));
        } else {
            string code = "show \"Hello World!\"\ncreate variable x as 10\nshow x + 5";
            sendResponse(s, getPage(code, "", "", false));
        }
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    } catch (...) {}
    
    shutdown(s, SD_SEND);
    closesocket(s);
}

// Starts the server and keeps it listening for connections
void Server::start() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa); // Initialize Windows Networking
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr; addr.sin_family = AF_INET; addr.sin_addr.s_addr = INADDR_ANY; addr.sin_port = htons(port);
    bind(s, (struct sockaddr*)&addr, sizeof(addr)); listen(s, 3);
    cout << "MiniLang Engine Ready! Open http://localhost:" << port << " in your browser." << endl;
    while (true) { SOCKET client = accept(s, NULL, NULL); if (client != INVALID_SOCKET) handle(client); }
}

} // namespace MiniLang
