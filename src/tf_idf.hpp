//
// Created by 1alex on 23.05.2026.
//

#ifndef TF_IDF_TF_IDF_HPP
#define TF_IDF_TF_IDF_HPP
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include "documents.hpp"
struct TermFrequency;
double getTermFrequency(const Document* doc, const std::string& word);
struct SearchResult {
    std::string filename;
    double relevance;
};
size_t getDocumentUniqueWordsCount(const Document* doc);
size_t getWordCountInDoc(const Document* doc, const std::string& word);
std::vector<SearchResult> executeQuery(const std::vector<std::unique_ptr<Document>>& documents, const std::string& query_string);
void processQuery(const std::vector<std::unique_ptr<Document>>& documents, const std::string& command_line);


#endif //TF_IDF_TF_IDF_HPP