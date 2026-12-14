#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

// Node structure for linked list
struct Node
{
    char data;
    Node *next;
    Node(char d) : data(d), next(nullptr) {}
};

// Stack ADT using singly linked list
class Stack
{
private:
    Node *top;

public:
    Stack() : top(nullptr) {}

    ~Stack()
    {
        while (!isEmpty())
            pop();
    }

    void push(char x)
    {
        Node *newNode = new Node(x);
        newNode->next = top;
        top = newNode;
    }

    char pop()
    {
        if (isEmpty())
        {
            cout << "Stack Underflow\n";
            return '\0';
        }
        Node *temp = top;
        char val = top->data;
        top = top->next;
        delete temp;
        return val;
    }

    char peek()
    {
        if (isEmpty())
            return '\0';
        return top->data;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }
};

// Operator precedence
int precedence(char op)
{
    if (op == '^')
        return 3;
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}

bool isOperator(char c)
{
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

// Infix to Postfix (prefixMode = true is used internally for prefix conversion)
string infixToPostfix(string infix, bool prefixMode = false)
{
    Stack st;
    string postfix = "";

    for (char c : infix)
    {
        if (isspace(c))
            continue;

        if (isalnum(c))
        {
            postfix += c;
        }
        else if (c == '(')
        {
            st.push(c);
        }
        else if (c == ')')
        {
            while (!st.isEmpty() && st.peek() != '(')
                postfix += st.pop();
            if (!st.isEmpty())
                st.pop(); // remove '('
        }
        else if (isOperator(c))
        {
            while (!st.isEmpty() && st.peek() != '(')
            {
                int pt = precedence(st.peek());
                int pc = precedence(c);
                bool popIt;
                if (c == '^')
                    popIt = prefixMode ? (pt >= pc) : (pt > pc);
                else
                    popIt = prefixMode ? (pt > pc) : (pt >= pc);
                if (!popIt)
                    break;
                postfix += st.pop();
            }
            st.push(c);
        }
    }

    while (!st.isEmpty())
    {
        char t = st.pop();
        if (t != '(')
            postfix += t;
    }
    return postfix;
}

// Infix to Prefix
string infixToPrefix(string infix)
{
    // Step 1: Reverse infix and swap brackets
    reverse(infix.begin(), infix.end());
    for (int i = 0; i < (int)infix.length(); i++)
    {
        if (infix[i] == '(')
            infix[i] = ')';
        else if (infix[i] == ')')
            infix[i] = '(';
    }

    // Step 2: Postfix of reversed expression (prefix rules)
    string result = infixToPostfix(infix, true);

    // Step 3: Reverse to get prefix
    reverse(result.begin(), result.end());
    return result;
}

int main()
{
    string infix;
    cout << "Enter an infix expression: ";
    getline(cin, infix);

    string postfix = infixToPostfix(infix);
    string prefix = infixToPrefix(infix);

    cout << "Infix   : " << infix << endl;
    cout << "Postfix : " << postfix << endl;
    cout << "Prefix  : " << prefix << endl;
    return 0;
}