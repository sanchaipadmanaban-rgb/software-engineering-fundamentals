#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string phone;
    std::string email;
};

class ContactManager {
private:
    std::vector<Contact> contacts;

public:
    void add(const Contact& contact) {
        contacts.push_back(contact);
    }

    void search(const std::string& query) const {
        bool found = false;
        for (const auto& c : contacts) {
            if (c.name.find(query) != std::string::npos) {
                std::cout << c.name << " | " << c.phone
                          << " | " << c.email << '\n';
                found = true;
            }
        }
        if (!found) std::cout << "No matching contacts.\n";
    }

    bool save(const std::string& filename) const {
        std::ofstream out(filename);
        if (!out) return false;

        for (const auto& c : contacts)
            out << c.name << "|" << c.phone << "|" << c.email << '\n';

        return true;
    }
};

int main() {
    ContactManager manager;

    manager.add({"Alice Johnson", "555-0101", "alice@example.com"});
    manager.add({"Bob Smith", "555-0102", "bob@example.com"});
    manager.add({"Asha Kumar", "555-0103", "asha@example.com"});

    std::cout << "Search results for 'A':\n";
    manager.search("A");

    if (manager.save("contacts.txt"))
        std::cout << "Contacts saved.\n";
    else
        std::cerr << "Could not save contacts.\n";

    return 0;
}
