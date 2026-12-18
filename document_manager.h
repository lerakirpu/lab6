#ifndef DOCUMENT_MANAGER_H
#define DOCUMENT_MANAGER_H

#include <memory>
#include <vector>
#include <algorithm>
#include "document.h"

class DocumentManager {
private:
    std::vector<std::unique_ptr<Document>> documents;
    Document* activeDocument = nullptr;

public:
    Document* createDocument(const std::string& name = "") {
        auto doc = std::make_unique<Document>(name);
        auto* docPtr = doc.get();
        documents.push_back(std::move(doc));
        activeDocument = docPtr;

        std::cout << "Документ #" << docPtr->getId() << " теперь активен" << std::endl;
        return docPtr;
    }

    bool removeDocument(int id) {
        auto it = std::find_if(documents.begin(), documents.end(),
            [id](const auto& doc) { return doc->getId() == id; });

        if (it != documents.end()) {
            std::cout << "Удаление документа #" << id << std::endl;

            if (activeDocument == it->get()) {
                activeDocument = nullptr;
                std::cout << "Активный документ удален" << std::endl;
            }

            documents.erase(it);
            return true;
        }
        std::cout << "Документ #" << id << " не найден" << std::endl;
        return false;
    }

    bool setActiveDocument(int id) {
        for (const auto& doc : documents) {
            if (doc->getId() == id) {
                activeDocument = doc.get();
                std::cout << "Активирован документ #" << id << std::endl;
                return true;
            }
        }
        std::cout << "Документ #" << id << " не найден" << std::endl;
        return false;
    }

    Document* getActiveDocument() const {
        return activeDocument;
    }

    Document* getDocument(int id) const {
        for (const auto& doc : documents) {
            if (doc->getId() == id) {
                return doc.get();
            }
        }
        return nullptr;
    }

    void listDocuments() const {
        std::cout << "\nСписок документов" << std::endl;
        if (documents.empty()) {
            std::cout << "Нет документов" << std::endl;
        } else {
            for (const auto& doc : documents) {
                std::cout << "Документ #" << doc->getId()
                          << ": \"" << doc->getName() << "\"";
                if (doc.get() == activeDocument) {
                    std::cout << " АКТИВНЫЙ";
                }
                std::cout << " (" << doc->getPrimitiveCount() << " примитивов)";
                std::cout << std::endl;
            }
        }
    }

    size_t getDocumentCount() const {
        return documents.size();
    }

    bool hasActiveDocument() const {
        return activeDocument != nullptr;
    }
};

#endif