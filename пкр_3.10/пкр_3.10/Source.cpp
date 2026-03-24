#include <iostream>
#include <string>
#include <vector>
#include <clocale>

struct Node {
    std::string identifier;
    std::vector<int> lineNumbers;
    Node* left;
    Node* right;

    Node(std::string id, int line)
        : identifier(id), left(nullptr), right(nullptr) {
        lineNumbers.push_back(line);
    }
};

Node* insertNode(Node* root, std::string id, int line) {
    if (root == nullptr) {
        return new Node(id, line);
    }

    if (id == root->identifier) {
        root->lineNumbers.push_back(line);
    }
    else if (id < root->identifier) {
        root->left = insertNode(root->left, id, line);
    }
    else {
        root->right = insertNode(root->right, id, line);
    }
    return root;
}

Node* findNode(Node* root, std::string id) {
    if (root == nullptr || root->identifier == id) {
        return root;
    }
    if (id < root->identifier) {
        return findNode(root->left, id);
    }
    return findNode(root->right, id);
}

Node* getMinNode(Node* root) {
    Node* current = root;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

Node* removeNode(Node* root, std::string id) {
    if (root == nullptr) return nullptr;

    if (id < root->identifier) {
        root->left = removeNode(root->left, id);
    }
    else if (id > root->identifier) {
        root->right = removeNode(root->right, id);
    }
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = getMinNode(root->right);
        root->identifier = temp->identifier;
        root->lineNumbers = temp->lineNumbers;
        root->right = removeNode(root->right, temp->identifier);
    }
    return root;
}

void printInOrder(Node* root) {
    if (root != nullptr) {
        printInOrder(root->left);
        std::cout << "Ідентифікатор: [" << root->identifier << "] | Рядки: ";
        for (size_t i = 0; i < root->lineNumbers.size(); ++i) {
            std::cout << root->lineNumbers[i] << (i == root->lineNumbers.size() - 1 ? "" : ", ");
        }
        std::cout << std::endl;
        printInOrder(root->right);
    }
}

void destroyTree(Node* root) {
    if (root != nullptr) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
    }
}


void menu() {
    std::cout << "\n========== МЕНЮ ==========\n";
    std::cout << "1. Додати ідентифікатор вручну\n";
    std::cout << "2. Пошук ідентифікатора\n";
    std::cout << "3. Видалити ідентифікатор\n";
    std::cout << "4. Вивести всі ідентифікатори (А-Я)\n";
    std::cout << "0. Вихід\n";
    std::cout << "--------------------------\n";
    std::cout << "Ваш вибір: ";
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Node* treeRoot = nullptr;
    int choice;
    std::string inputId;
    int inputLine;

    do {
        menu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1:
            std::cout << "Введіть назву (ідентифікатор): ";
            std::cin >> inputId;
            std::cout << "Введіть номер рядка: ";
            std::cin >> inputLine;
            treeRoot = insertNode(treeRoot, inputId, inputLine);
            std::cout << "Додано успішно.\n";
            break;

        case 2:
            std::cout << "Що шукаємо? ";
            std::cin >> inputId;
            if (Node* result = findNode(treeRoot, inputId)) {
                std::cout << "Знайдено! Номери рядків: ";
                for (int n : result->lineNumbers) std::cout << n << " ";
                std::cout << std::endl;
            }
            else {
                std::cout << "Такого ідентифікатора немає.\n";
            }
            break;

        case 3:
            std::cout << "Введіть ID для видалення: ";
            std::cin >> inputId;
            treeRoot = removeNode(treeRoot, inputId);
            std::cout << "Виконано.\n";
            break;

        case 4:
            if (treeRoot == nullptr) std::cout << "Дерево порожнє.\n";
            else printInOrder(treeRoot);
            break;

        case 0:
            std::cout << "Програму завершено.\n";
            break;

        default:
            std::cout << "Невірний пункт меню.\n";
        }
    } while (choice != 0);

    destroyTree(treeRoot);
    return 0;
}