#include <iostream>
#include <string>
#include <vector>
#include <utility>

class Part {
protected:
    std::string code;
    double weight;

    Part(const std::string& code, double weight)
        : code(code), weight(weight) {
    }

    template <typename T, typename... Args>
    friend void createAndStore(std::vector<Part*>& storage, Args&&... args);

public:
    virtual ~Part() {}

    virtual void info() const {
        std::cout << "[Part] Code: " << code
            << " | Weight: " << weight << " kg\n";
    }
};

class Assembly : public Part {
protected:
    int componentsCount;

    Assembly(const std::string& code, double weight, int componentsCount)
        : Part(code, weight), componentsCount(componentsCount) {
    }

    template <typename T, typename... Args>
    friend void createAndStore(std::vector<Part*>& storage, Args&&... args);

public:
    void info() const override {
        std::cout << "[Assembly] Code: " << code
            << " | Weight: " << weight << " kg"
            << " | Components: " << componentsCount << " pcs\n";
    }
};

template <typename T, typename... Args>
void createAndStore(std::vector<Part*>& storage, Args&&... args) {
    storage.push_back(new T(std::forward<Args>(args)...));
}

int main() {
    std::vector<Part*> storage;

    createAndStore<Part>(storage, "SHF-409", 2.35);
    createAndStore<Assembly>(storage, "GRBX-812", 18.70, 14);
    createAndStore<Part>(storage, "BRG-117", 0.64);
    createAndStore<Assembly>(storage, "PMP-305", 11.25, 9);

    std::cout << "=== Storage contents (" << storage.size() << " items) ===\n";
    for (size_t i = 0; i < storage.size(); ++i) {
        std::cout << i + 1 << ". ";
        storage[i]->info();
    }

    for (Part* item : storage) {
        delete item;
    }
    storage.clear();

    std::cout << "\nMemory successfully freed. Storage size: " << storage.size() << "\n";
    return 0;
}
