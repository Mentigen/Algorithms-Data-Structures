#include <iostream> // O(N) && O(N)
#include <cstring>

void fast_io() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
}

struct ElementCountNode {
    long long counts[26] = {};
    ElementCountNode* previous = nullptr; 
};

ElementCountNode* closedNode = nullptr;

ElementCountNode* currentNode = nullptr;

char currentElement = 0;
long long currentCount = 0;

void finalizeElement() {
    if (closedNode != nullptr) {
        if (currentCount > 1) {
            for (int i = 0; i < 26; ++i) {
                closedNode->counts[i] *= currentCount;
            }
        }
        for (int i = 0; i < 26; ++i) {
            currentNode->counts[i] += closedNode->counts[i];
        }
        delete closedNode;
        closedNode = nullptr;
        currentCount = 0;
    }
    else {
        if (currentElement != 0) {
            if (currentCount > 0) {
                currentNode->counts[currentElement - 'A'] += currentCount;
                currentCount = 0;
            }
            else {
                currentNode->counts[currentElement - 'A'] += 1;
            }
        }
    }
}

int main() {
    fast_io();
    
    currentNode = new ElementCountNode();
    currentNode->previous = nullptr;

    const int MAX_SIZE = 10000010;
    char* inputStr = new char[MAX_SIZE];
    std::cin.getline(inputStr, MAX_SIZE);
    inputStr[strlen(inputStr)] = ' ';

    char* ptr = inputStr;

    while (const char currentChar = *ptr++) {
        if (currentChar >= 'A' && currentChar <= 'Z') {
            finalizeElement();
            currentElement = currentChar;
        }
        else if (currentChar >= '0' && currentChar <= '9') {
            currentCount = currentCount * 10 + (currentChar - '0');
        }
        else if (currentChar == '(') {
            finalizeElement();
            currentElement = 0;
            ElementCountNode* newNode = new ElementCountNode();
            newNode->previous = currentNode;
            currentNode = newNode;
        }
        else if (currentChar == ')') {
            finalizeElement();
            currentElement = 0;

            closedNode = currentNode;
            currentNode = currentNode->previous;
        }
        else {
            finalizeElement();
            break;
        }
    }

    for (int i = 0; i < 26; ++i) {
        if (currentNode->counts[i] != 0) {
            std::cout << static_cast<char>('A' + i);
            if (currentNode->counts[i] > 1) {
                std::cout << currentNode->counts[i];
            }
        }
    }

    while (currentNode != nullptr) {
        ElementCountNode* temp = currentNode->previous;
        delete currentNode;
        currentNode = temp;
    }

    delete[] inputStr;

    return 0;
}
