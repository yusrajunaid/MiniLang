#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std; // Using Namespace std (as requested)

// ============================================================
// 1. NAMESPACES
// ============================================================
namespace MiniLangCore {

    // ============================================================
    // 2. STATIC MEMBERS & ACCESS SPECIFIERS
    // ============================================================
    class SystemInfo {
    public:
        static int totalObjects; // Static Data Member
        static void showStatus() { // Static Member Function
            cout << "[System] Total OOP Objects created: " << totalObjects << endl;
        }
    };
    int SystemInfo::totalObjects = 0;

    // ============================================================
    // 3. ENCAPSULATION & DATA MEMBERS
    // ============================================================
    class Value {
    private:
        string data; // Private Data Member (Encapsulation)
    public:
        Value() { data = ""; SystemInfo::totalObjects++; }
        Value(string s) : data(s) { SystemInfo::totalObjects++; }
        
        // Copy Constructor
        Value(const Value &other) {
            data = other.data;
            SystemInfo::totalObjects++;
            cout << "[Copy Constructor] Copied Value: " << data << endl;
        }

        // Assignment Operator Overloading
        Value& operator=(const Value &other) {
            if (this != &other) {
                data = other.data;
            }
            cout << "[Assignment Operator] Assigned Value: " << data << endl;
            return *this;
        }

        // Operator Overloading (+)
        Value operator+(const Value& other) {
            return Value(this->data + other.data);
        }

        string str() { return data; }
    };

    // ============================================================
    // 4. ABSTRACTION & INTERFACE (Pure Virtual Functions)
    // ============================================================
    class Node {
    public:
        // Constructor & Destructor
        Node() { SystemInfo::totalObjects++; }
        virtual ~Node() {} // Virtual Destructor
        
        // Pure Virtual Function (Makes this an Abstract Class/Interface)
        virtual void execute() = 0; 
    };

    // ============================================================
    // 5. INHERITANCE & POLYMORPHISM
    // ============================================================
    class PrintNode : public Node { // Inheritance
    private:
        Value content;
    public:
        PrintNode(Value v) : content(v) {}

        // Method Overriding (Polymorphism / Dynamic Binding)
        void execute() override {
            cout << "MiniLang Output: " << content.str() << endl;
        }
    };

    // Function Overloading (Static Binding)
    class Utils {
    public:
        void log(string s) { cout << "[Log]: " << s << endl; }
        void log(int i) { cout << "[Log]: Number " << i << endl; }
    };

    // ============================================================
    // 6. ASSOCIATION, AGGREGATION, COMPOSITION
    // ============================================================
    
    // Composition: Part of the whole, created/destroyed together
    class Heart {
    public:
        Heart() { cout << "[Composition] Engine Heart Created." << endl; }
    };

    class Interpreter {
    private:
        Heart heart; // Composition
        vector<Node*> nodes; // Aggregation (Nodes can exist outside)
        Utils* utils; // Association (Pointer to another class)

    public:
        Interpreter(Utils* u) : utils(u) {
            cout << "[Interpreter] Created with This Pointer: " << this << endl;
        }

        void addNode(Node* n) { nodes.push_back(n); }

        // Exception Handling
        void run() {
            try {
                if (nodes.empty()) throw "Empty Program!";
                for (auto n : nodes) n->execute();
            }
            catch (const char* e) {
                cout << "Exception Caught: " << e << endl;
            }
        }

        ~Interpreter() {
            for (auto n : nodes) delete n;
            cout << "[Interpreter] Cleaned up." << endl;
        }
    };

    // ============================================================
    // 7. FRIEND FUNCTIONS & FRIEND CLASSES
    // ============================================================
    class SecureData {
    private:
        string secret = "VIVA-KEY-123";
        friend void revealSecret(SecureData &s); // Friend Function
        friend class Admin; // Friend Class
    };

    void revealSecret(SecureData &s) {
        cout << "[Friend Function] Secret is: " << s.secret << endl;
    }

    class Admin {
    public:
        void showSecret(SecureData &s) {
            cout << "[Friend Class] Admin Access: " << s.secret << endl;
        }
    };

    // ============================================================
    // 8. TEMPLATES
    // ============================================================
    template <typename T>
    class Storage {
    public:
        T item;
        Storage(T i) : item(i) {}
        void display() { cout << "[Template] Stored: " << item << endl; }
    };

} // End of Namespace

// ============================================================
// 9. MESSAGE PASSING (Using the components)
// ============================================================
int main() {
    using namespace MiniLangCore;

    Utils myUtils;
    Interpreter* engine = new Interpreter(&myUtils);

    // Message Passing: Sending instructions to the engine
    engine->addNode(new PrintNode(Value("Hello World")));
    engine->addNode(new PrintNode(Value("OOP Project is Ready!")));

    engine->run();

    // Demonstrate static members
    SystemInfo::showStatus();

    // Demonstrate Friends
    SecureData data;
    revealSecret(data);
    Admin admin;
    admin.showSecret(data);

    // Demonstrate Templates
    Storage<double> s(3.14);
    s.display();

    delete engine;
    return 0;
}
