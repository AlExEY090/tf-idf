#include "documents.hpp"
#include <fstream>
#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <cctype>
struct Line {
    std::string data;
    operator const std::string&() const { return data; }
};
std::istream& operator>>(std::istream& is, Line& line) {
    return std::getline(is, line.data);
}
std::string cleanWord(std::string word) {
    std::transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    auto new_end = std::remove_if(word.begin(), word.end(), [](unsigned char c) {
        return std::ispunct(c);
    });
    word.erase(new_end, word.end());
    return word;
}
std::string getDocumentName(const Document* doc) {
    return doc ? doc->filename : "";
}

size_t getDocumentWordsCount(const Document* doc) {
    return doc ? doc->total_words_count : 0;
}
std::vector<std::unique_ptr<Document>> loadDocuments(const std::string& file_list) {
    std::vector<std::unique_ptr<Document>> documents;
    std::ifstream list_file(file_list);
    if (!list_file.is_open()) return documents;

    std::for_each(
        std::istream_iterator<Line>(list_file),
        std::istream_iterator<Line>(),
        [&documents](const Line& line) {
            std::string docname = line.data;
            if (docname.empty()) return;

            std::ifstream docfile(docname);
            if (!docfile.is_open()) return;

            auto doc = std::make_unique<Document>();
            doc->filename = docname;

            std::for_each(
                std::istream_iterator<std::string>(docfile),
                std::istream_iterator<std::string>(),
                [&doc](std::string raw_word) {
                    std::string cleaned = cleanWord(raw_word);
                    if (!cleaned.empty()) {
                        doc->word_counts[cleaned]++;
                        doc->total_words_count++;
                    }
                }
            );

            documents.push_back(std::move(doc));
        }
    );
    return documents;
}
