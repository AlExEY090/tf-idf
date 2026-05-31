#include <iostream>
#include "tf_idf.hpp"

int main() {
    auto docs = loadDocuments("documents.txt");
    if (docs.empty()) {
        std::cerr << "Error: No documents loaded.\n";
        return 1;
    }
    std::string user_input;
    while (std::getline(std::cin, user_input)) {
        if (user_input == "EXIT" || user_input.empty()) break;

        processQuery(docs, user_input);
        std::cout << "\n";
    }
    return 0;
}
