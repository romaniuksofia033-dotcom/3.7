#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// ===== Інформаційний елемент =====
struct Applicant {
    string surname;
    int score;
    string docType; // "original" або "duplicate"
};

// ===== Вузол списку =====
struct Node {
    Applicant data;
    Node* next;
};

// ===== Створення нового вузла =====
Node* createNode(const Applicant& app) {
    Node* newNode = new Node;
    newNode->data = app;
    newNode->next = nullptr;
    return newNode;
}

// ===== Додавання в кінець списку =====
Node* append(Node* head, const Applicant& app) {
    Node* newNode = createNode(app);

    if (!head)
        return newNode;

    Node* temp = head;
    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
    return head;
}

// ===== Введення з клавіатури =====
Node* inputFromKeyboard() {
    Node* head = nullptr;
    int n;

    cout << "Enter number of applicants: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Applicant app;

        cout << "\nApplicant " << i + 1 << ":\n";
        cout << "Surname: ";
        cin >> app.surname;

        cout << "Score: ";
        cin >> app.score;

        cout << "Document type (original/duplicate): ";
        cin >> app.docType;

        head = append(head, app);
    }

    return head;
}

// ===== Виведення списку =====
void printList(Node* head) {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;
    while (temp) {
        cout << temp->data.surname << " | "
            << temp->data.score << " | "
            << temp->data.docType << endl;
        temp = temp->next;
    }
}

// ===== Фільтрація за прохідним балом =====
Node* filterByScore(Node* head, int passScore) {
    Node* newHead = nullptr;

    Node* temp = head;
    while (temp) {
        if (temp->data.score >= passScore) {
            newHead = append(newHead, temp->data);
        }
        temp = temp->next;
    }

    return newHead;
}

// ===== Очищення пам’яті =====
void freeList(Node* head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// ===== MAIN =====
int main() {
    Node* head = inputFromKeyboard();

    cout << "\n=== INPUT LIST ===\n";
    printList(head);

    int passScore;
    cout << "\nEnter passing score: ";
    cin >> passScore;

    Node* passed = filterByScore(head, passScore);

    cout << "\n=== PASSED APPLICANTS ===\n";
    printList(passed);

    freeList(head);
    freeList(passed);

    return 0;
}