//
// Created by 1alex on 23.05.2026.
//

#ifndef TF_IDF_DOCUMENTS_HPP
#define TF_IDF_DOCUMENTS_HPP
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
struct Document {
    std::string filename;
    std::unordered_map<std::string, size_t> word_counts;
    size_t total_words_count = 0;
};
std::vector<std::unique_ptr<Document>> loadDocuments(const std::string& file_list);
std::string getDocumentName(const Document* doc);
std::string cleanWord(std::string word);
size_t getDocumentWordsCount(const Document* doc);

#endif //TF_IDF_DOCUMENTS_HPP