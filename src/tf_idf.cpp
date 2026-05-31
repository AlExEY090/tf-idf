
#include "documents.hpp"
#include "tf_idf.hpp"
#include <cmath>
#include <sstream>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
struct TermFrequency {
    std::string word;
    double tf_value;
};
double getTermFrequency(const Document* doc, const std::string& word) {
    if (!doc || doc->total_words_count == 0) return 0.0;
    auto it = doc->word_counts.find(word);
    if (it == doc->word_counts.end()) return 0.0;
    return static_cast<double>(it->second) / doc->total_words_count;
}


double calculateIDF(const std::vector<std::unique_ptr<Document>>& documents, const std::string& word) {
    if (documents.empty()) {
        return 0.0;
    }
    std::string cleaned_word = cleanWord(word);
    if (cleaned_word.empty()) {
        return 0.0;
    }
    long long docs_with_word = std::count_if(
        documents.begin(),
        documents.end(),
        [&cleaned_word](const std::unique_ptr<Document>& doc) {
            return doc && doc->word_counts.count(cleaned_word) > 0;
        }
    );
    if (docs_with_word == 0) {
        return 0.0;
    }
    double total_docs = static_cast<double>(documents.size());
    return std::log10(total_docs / static_cast<double>(docs_with_word));
}
double calculateTFIDF(const Document* doc, const std::vector<std::unique_ptr<Document>>& documents, const std::string& word) {
    double tf = getTermFrequency(doc, word);
    if (tf == 0.0) return 0.0;

    double idf = calculateIDF(documents, word);
    return tf * idf;
}


std::vector<SearchResult> executeQuery(const std::vector<std::unique_ptr<Document>>& documents, const std::string& query_string) {

    std::vector<std::string> query_words;
    std::stringstream ss(query_string);

    std::for_each(
        std::istream_iterator<std::string>(ss),
        std::istream_iterator<std::string>(),
        [&query_words](std::string raw_word) {
            std::string cleaned = cleanWord(raw_word);
            if (!cleaned.empty()) {
                query_words.push_back(cleaned);
            }
        }
    );


    std::vector<SearchResult> results;

    std::for_each(documents.begin(), documents.end(), [&](const std::unique_ptr<Document>& doc) {
        if (!doc) return;
        double total_relevance = 0.0;
        std::for_each(query_words.begin(), query_words.end(), [&](const std::string& word) {
            total_relevance += calculateTFIDF(doc.get(), documents, word);
        });
        if (total_relevance > 0.0) {
            results.push_back({ getDocumentName(doc.get()), total_relevance });
        }
    });
    std::sort(results.begin(), results.end(), [](const SearchResult& a, const SearchResult& b) {
        if (std::abs(a.relevance - b.relevance) < 1e-9) {
            return a.filename < b.filename;
        }
        return a.relevance > b.relevance;
    });

    return results;
}
size_t getDocumentUniqueWordsCount(const Document* doc) {
    return doc ? doc->word_counts.size() : 0;
}
size_t getWordCountInDoc(const Document* doc, const std::string& word) {
    if (!doc) return 0;
    std::string cleaned = cleanWord(word);
    auto it = doc->word_counts.find(cleaned);
    return (it != doc->word_counts.end()) ? it->second : 0;
}


void processQuery(const std::vector<std::unique_ptr<Document>>& documents, const std::string& command_line) {
    std::stringstream ss(command_line);
    std::string command;
    ss >> command;
    if (command == "WORD") {
        std::string word;
        ss >> word;
        std::string cleaned = cleanWord(word);
        long long docs_with_word = std::count_if(documents.begin(), documents.end(), [&cleaned](const auto& doc) {
            return doc && doc->word_counts.count(cleaned) > 0;
        });
        double idf = calculateIDF(documents, cleaned);
        std::cout << "Word: " << word << "\n"
                  << "Documents total: " << documents.size() << "\n"
                  << "Documents with word: " << docs_with_word << "\n"
                  << "IDF: " << std::fixed << std::setprecision(4) << idf << "\n"
                  << "Appears in:\n";
        std::for_each(documents.begin(), documents.end(), [&cleaned](const auto& doc) {
            if (doc && doc->word_counts.count(cleaned) > 0) {
                std::cout << "  - " << getDocumentName(doc.get()) << "\n";
            }
        });
    }
    else if (command == "WORD_IN_DOC") {
        std::string word, docname;
        ss >> word >> docname;
        std::string cleaned = cleanWord(word);
        auto it = std::find_if(documents.begin(), documents.end(), [&docname](const auto& doc) {
            return doc && getDocumentName(doc.get()) == docname;
        });

        if (it != documents.end()) {
            const Document* doc = it->get();
            size_t count = getWordCountInDoc(doc, cleaned);
            double tf = getTermFrequency(doc, cleaned);
            double tf_idf = calculateTFIDF(doc, documents, cleaned);

            std::cout << "Word: " << word << "\n"
                      << "Document: " << docname << "\n"
                      << "Count: " << count << "\n"
                      << "TF: " << std::fixed << std::setprecision(4) << tf << "\n"
                      << "TF-IDF: " << tf_idf << "\n";
        } else {
            std::cout << "Document " << docname << " not found\n";
        }
    }
    else if (command == "DOC") {
        std::string docname;
        ss >> docname;

        auto it = std::find_if(documents.begin(), documents.end(), [&docname](const auto& doc) {
            return doc && getDocumentName(doc.get()) == docname;
        });

        if (it != documents.end()) {
            const Document* doc = it->get();
            std::cout << "Document: " << docname << "\n"
                      << "Total words: " << getDocumentWordsCount(doc) << "\n"
                      << "Unique words: " << getDocumentUniqueWordsCount(doc) << "\n\n";
            std::vector<std::pair<std::string, size_t>> top_words(doc->word_counts.begin(), doc->word_counts.end());
            std::sort(top_words.begin(), top_words.end(), [](const auto& a, const auto& b) {
                return a.second > b.second;
            });

            std::cout << "Top words:\n";
            size_t limit = std::min(top_words.size(), size_t(5));
            for (size_t i = 0; i < limit; ++i) {
                double tf = static_cast<double>(top_words[i].second) / getDocumentWordsCount(doc);
                std::cout << i + 1 << ". " << top_words[i].first
                          << " (" << std::fixed << std::setprecision(4) << tf << ")\n";
            }
        } else {
            std::cout << "Document " << docname << " not found\n";
        }
    }
    else if (command == "QUERY") {
        auto search_results = executeQuery(documents, command_line.substr(6));
        if (search_results.empty()) {
            std::cout << "No documents match the query\n";
        } else {
            std::cout << "Search results:\n";
            std::for_each(search_results.begin(), search_results.end(), [](const auto& res) {
                std::cout << "  - " << res.filename << " (Relevance: " << res.relevance << ")\n";
            });
        }
    }
    else {
        std::cout << "Unknown command: " << command << "\n";
    }
}
