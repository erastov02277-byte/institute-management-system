#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <chrono>
#include <clocale>
#include <memory>
#include <locale>
#include <codecvt>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Function for setting up console encoding.
void setupConsoleEncoding() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    std::setlocale(LC_ALL, "Russian");

    try {
        std::locale::global(std::locale(""));
        std::wcin.imbue(std::locale());
        std::wcout.imbue(std::locale());
    }
    catch (...) {
    }
}

// Stores the auditorium number and the number of seats.
struct Auditorium {
    int number{};
    int seats{};
};

// Used to display search results across all institutes:
// institute name, building number, auditorium number, and number of seats.
struct AuditoriumSearchResult {
    std::wstring instituteName;
    int buildingNumber{};
    int auditoriumNumber{};
    int seats{};
};

// Dynamic stack of auditoriums.
// Used inside each educational building.
// Works according to the LIFO principle: the last added auditorium is on top.
class AuditoriumStack {
private:
    // Stack node.
    // Stores auditorium data and a pointer to the next node.
    struct Node {
        Auditorium data;
        Node* next;

        // Constructor function for a stack node.
        Node(const Auditorium& a, Node* n = nullptr)
            : data(a), next(n) {
        }
    };

    // Pointer to the top of the stack.
    Node* topNode;

public:
    // Creates an empty stack.
    // Constructor function for the auditorium stack.
    AuditoriumStack() : topNode(nullptr) {}

    // Destructor frees dynamic memory.
    // Destructor function for the auditorium stack.
    ~AuditoriumStack() {
        clear();
    }

    // Copying is disabled to avoid pointer-related errors.
    AuditoriumStack(const AuditoriumStack&) = delete;
    AuditoriumStack& operator=(const AuditoriumStack&) = delete;

    // Adds an auditorium to the top of the stack.
    // Function for adding an auditorium to the stack.
    void push(int number, int seats) {
        Auditorium auditorium{ number, seats };
        topNode = new Node(auditorium, topNode);
    }

    // Removes the top auditorium from the stack.
    // Function for removing the top stack element.
    bool pop() {
        if (!topNode) {
            return false;
        }

        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;

        return true;
    }

    // Checks whether the stack is empty.
    // Function for checking whether the stack is empty.
    bool isEmpty() const {
        return topNode == nullptr;
    }

    // Removes an auditorium by number.
    // Used to remove not only the top element but any stack element.
    // Function for removing an auditorium by number.
    bool removeByNumber(int number) {
        if (!topNode) {
            return false;
        }

        if (topNode->data.number == number) {
            return pop();
        }

        Node* prev = topNode;
        Node* cur = topNode->next;

        while (cur) {
            if (cur->data.number == number) {
                prev->next = cur->next;
                delete cur;
                return true;
            }

            prev = cur;
            cur = cur->next;
        }

        return false;
    }

    // Searches for an auditorium by number and returns a pointer to it.
    // Function for searching an auditorium by number.
    Auditorium* find(int number) {
        Node* cur = topNode;

        while (cur) {
            if (cur->data.number == number) {
                return &cur->data;
            }

            cur = cur->next;
        }

        return nullptr;
    }

    // Const version of the search function.
    // Used when the object cannot be modified.
    // Function for searching an auditorium by number in a const object.
    const Auditorium* find(int number) const {
        Node* cur = topNode;

        while (cur) {
            if (cur->data.number == number) {
                return &cur->data;
            }

            cur = cur->next;
        }

        return nullptr;
    }

    // Returns the number of auditoriums in the stack.
    // Function for counting the number of auditoriums.
    int size() const {
        int count = 0;
        Node* cur = topNode;

        while (cur) {
            ++count;
            cur = cur->next;
        }

        return count;
    }

    // Converts the stack to a temporary vector.
    // This is useful for output, file saving, and iterating through elements.
    // Function for converting the stack to a temporary list.
    std::vector<Auditorium> toVectorFromTop() const {
        std::vector<Auditorium> result;
        Node* cur = topNode;

        while (cur) {
            result.push_back(cur->data);
            cur = cur->next;
        }

        return result;
    }

    // Completely clears the stack and frees memory for all nodes.
    // Function for clearing the stack.
    void clear() {
        while (topNode) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

// Educational building structure.
// Stores the building number and the auditorium stack for this building.
struct Building {
    int number{};
    AuditoriumStack auditoriums;
};

// Dynamic queue of educational buildings.
// Used inside an institute.
// Works according to the FIFO principle: the first added building is at the front of the queue.
class BuildingQueue {
private:
    // Queue node.
    // Stores one building and a pointer to the next node.
    struct Node {
        Building data;
        Node* next;

        // Constructor function for a queue node.
        explicit Node(int buildingNumber) : next(nullptr) {
            data.number = buildingNumber;
        }
    };

    Node* frontNode;
    Node* rearNode;

public:
    // Creates an empty queue.
    // Constructor function for the building queue.
    BuildingQueue() : frontNode(nullptr), rearNode(nullptr) {}

    // Destructor clears the queue.
    // Destructor function for the building queue.
    ~BuildingQueue() {
        clear();
    }

    // Copying is disabled because the queue uses dynamic memory.
    BuildingQueue(const BuildingQueue&) = delete;
    BuildingQueue& operator=(const BuildingQueue&) = delete;

    // Adds an educational building to the end of the queue.
    // Function for adding a building to the queue.
    void enqueue(int buildingNumber) {
        Node* node = new Node(buildingNumber);

        if (!rearNode) {
            frontNode = rearNode = node;
        }
        else {
            rearNode->next = node;
            rearNode = node;
        }
    }

    // Removes an educational building by number.
    // Function for removing a building by number.
    bool removeByNumber(int buildingNumber) {
        if (!frontNode) {
            return false;
        }

        if (frontNode->data.number == buildingNumber) {
            Node* temp = frontNode;
            frontNode = frontNode->next;

            if (!frontNode) {
                rearNode = nullptr;
            }

            delete temp;
            return true;
        }

        Node* prev = frontNode;
        Node* cur = frontNode->next;

        while (cur) {
            if (cur->data.number == buildingNumber) {
                prev->next = cur->next;

                if (cur == rearNode) {
                    rearNode = prev;
                }

                delete cur;
                return true;
            }

            prev = cur;
            cur = cur->next;
        }

        return false;
    }

    // Function for searching a building by number.
    Building* find(int buildingNumber) {
        Node* cur = frontNode;

        while (cur) {
            if (cur->data.number == buildingNumber) {
                return &cur->data;
            }

            cur = cur->next;
        }

        return nullptr;
    }

    // Function for searching a building by number in a const object.
    const Building* find(int buildingNumber) const {
        Node* cur = frontNode;

        while (cur) {
            if (cur->data.number == buildingNumber) {
                return &cur->data;
            }

            cur = cur->next;
        }

        return nullptr;
    }

    // Used when saving the structure to a file.
    // Function for getting the numbers of all buildings.
    std::vector<int> buildingNumbers() const {
        std::vector<int> result;
        Node* cur = frontNode;

        while (cur) {
            result.push_back(cur->data.number);
            cur = cur->next;
        }

        return result;
    }

    // Universal iteration through all buildings.
    // Allows the passed function to be executed for each building.
    // Function for iterating through all buildings in the queue.
    template <typename Func>
    void forEach(Func func) {
        Node* cur = frontNode;

        while (cur) {
            func(cur->data);
            cur = cur->next;
        }
    }

    // Function for iterating through all buildings in the queue for a const object.
    template <typename Func>
    void forEach(Func func) const {
        Node* cur = frontNode;

        while (cur) {
            func(cur->data);
            cur = cur->next;
        }
    }

    // Function for clearing the queue.
    void clear() {
        while (frontNode) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = nullptr;
    }
};

// Enumeration of possible results when adding an auditorium.
// Needed to show the user the exact reason for an error.
enum class AddAuditoriumResult {
    Success,
    BuildingNotFound,
    AuditoriumAlreadyExists,
    InvalidSeats
};

// Class representing one institute.
// Contains the institute name and a queue of educational buildings.
class Institute {
private:
    std::wstring name;
    BuildingQueue buildings;

public:
    // Creates an institute with the specified name.
    // Constructor function for an institute.
    explicit Institute(const std::wstring& instituteName = L"")
        : name(instituteName) {
    }

    // Changes the institute name.
    // Function for changing the institute name.
    void setName(const std::wstring& instituteName) {
        name = instituteName;
    }

    // Returns the institute name.
    // Function for getting the institute name.
    const std::wstring& getName() const {
        return name;
    }

    // Adds an educational building to the building queue.
    // Function for adding a building to an institute.
    bool addBuilding(int buildingNumber) {
        if (buildings.find(buildingNumber)) {
            return false;
        }

        buildings.enqueue(buildingNumber);
        return true;
    }

    // Removes an educational building by number.
    // Function for removing a building from an institute.
    bool removeBuilding(int buildingNumber) {
        return buildings.removeByNumber(buildingNumber);
    }

    // Adds an auditorium to a specific building.
    // Function for adding an auditorium to a building.
    AddAuditoriumResult addAuditorium(int buildingNumber, int auditoriumNumber, int seats) {
        if (seats <= 0) {
            return AddAuditoriumResult::InvalidSeats;
        }

        Building* building = buildings.find(buildingNumber);

        if (!building) {
            return AddAuditoriumResult::BuildingNotFound;
        }

        if (building->auditoriums.find(auditoriumNumber)) {
            return AddAuditoriumResult::AuditoriumAlreadyExists;
        }

        building->auditoriums.push(auditoriumNumber, seats);
        return AddAuditoriumResult::Success;
    }

    // Removes an auditorium from the selected building.
    // Function for removing an auditorium from a building.
    bool removeAuditorium(int buildingNumber, int auditoriumNumber) {
        Building* building = buildings.find(buildingNumber);

        if (!building) {
            return false;
        }

        return building->auditoriums.removeByNumber(auditoriumNumber);
    }

    // Searches for auditoriums with the specified number inside one institute.
    // Results are added to the shared results list.
    // Function for searching an auditorium inside an institute.
    void findAuditoriums(
        int auditoriumNumber,
        std::vector<AuditoriumSearchResult>& results
    ) const {
        buildings.forEach([&](const Building& building) {
            std::vector<Auditorium> list = building.auditoriums.toVectorFromTop();

            for (const auto& auditorium : list) {
                if (auditorium.number == auditoriumNumber) {
                    AuditoriumSearchResult result;
                    result.instituteName = name;
                    result.buildingNumber = building.number;
                    result.auditoriumNumber = auditorium.number;
                    result.seats = auditorium.seats;
                    results.push_back(result);
                }
            }
            });
    }

    // Prints only buildings and auditoriums without the institute header.
    // Used when printing all institutes together.
    // Function for printing buildings and auditoriums.
    void printBuildingsOnly() const {
        bool hasBuildings = false;

        buildings.forEach([&](const Building& building) {
            hasBuildings = true;

            std::wcout << L"Учебное здание № " << building.number << L"\n";

            std::vector<Auditorium> list = building.auditoriums.toVectorFromTop();

            if (list.empty()) {
                std::wcout << L"  Аудитории отсутствуют\n";
            }
            else {
                for (const auto& auditorium : list) {
                    std::wcout << L"  Аудитория " << auditorium.number
                        << L", мест: " << auditorium.seats << L"\n";
                }
            }

            std::wcout << L"---------------------------------------------\n";
            });

        if (!hasBuildings) {
            std::wcout << L"Учебные здания отсутствуют.\n";
            std::wcout << L"---------------------------------------------\n";
        }
    }

    // Prints the full structure of one institute.
    // Function for printing the full institute structure.
    void print() const {
        std::wcout << L"\nИнститут: " << name << L"\n";
        std::wcout << L"---------------------------------------------\n";
        printBuildingsOnly();
    }

    // Saves one institute to a text file.
    // Performs structure serialization: institute -> buildings -> auditoriums.
    // Function for saving an institute to a file.
    bool saveToFile(const std::wstring& fileName) const {
        std::string narrowFileName(fileName.begin(), fileName.end());
        std::wofstream out(narrowFileName, std::ios::binary);

        if (!out) {
            return false;
        }

        out.imbue(std::locale(out.getloc(), new std::codecvt_utf8_utf16<wchar_t>));

        out << name << L"\n";

        std::vector<int> nums = buildings.buildingNumbers();
        out << nums.size() << L"\n";

        buildings.forEach([&](const Building& building) {
            std::vector<Auditorium> list = building.auditoriums.toVectorFromTop();

            out << building.number << L" " << list.size() << L"\n";

            for (const auto& auditorium : list) {
                out << auditorium.number << L" " << auditorium.seats << L"\n";
            }
            });

        return true;
    }

    // Loads one institute from a text file.
    // Performs deserialization: restores buildings and auditoriums.
    // Function for loading an institute from a file.
    bool loadFromFile(const std::wstring& fileName) {
        std::string narrowFileName(fileName.begin(), fileName.end());
        std::wifstream in(narrowFileName, std::ios::binary);

        if (!in) {
            return false;
        }

        in.imbue(std::locale(in.getloc(), new std::codecvt_utf8_utf16<wchar_t>));

        buildings.clear();

        std::getline(in, name);

        size_t buildingCount = 0;
        in >> buildingCount;

        for (size_t i = 0; i < buildingCount; ++i) {
            int buildingNumber = 0;
            int auditoriumCount = 0;

            in >> buildingNumber >> auditoriumCount;
            addBuilding(buildingNumber);

            std::vector<Auditorium> temp;

            for (int j = 0; j < auditoriumCount; ++j) {
                Auditorium a{};
                in >> a.number >> a.seats;
                temp.push_back(a);
            }

            // Auditoriums are added in reverse order,
            // so that the stack order is preserved after loading.
            for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
                addAuditorium(buildingNumber, it->number, it->seats);
            }
        }

        return true;
    }
};

// Class representing the institute system.
// Stores multiple institutes and performs system-level operations.
class InstituteSystem {
private:
    std::vector<std::unique_ptr<Institute>> institutes;

public:
    // Checks whether the list of institutes is empty.
    // Function for checking whether the system is empty.
    bool isEmpty() const {
        return institutes.empty();
    }

    // Completely clears the entire structure: institutes, buildings, and auditoriums.
    // Function for completely clearing the structure.
    void clearAll() {
        institutes.clear();
    }

    // Adds a new institute.
    // Function for adding an institute.
    void addInstitute(const std::wstring& name) {
        institutes.push_back(std::make_unique<Institute>(name));
    }

    // Adds an institute that was loaded from a file.
    // Function for adding a loaded institute.
    void addLoadedInstitute(std::unique_ptr<Institute> institute) {
        institutes.push_back(std::move(institute));
    }

    // Returns an institute by its number in the list.
    // Function for selecting an institute by number.
    Institute* getInstituteByNumber(int numberInList) {
        int index = numberInList - 1;

        if (index < 0 || index >= static_cast<int>(institutes.size())) {
            return nullptr;
        }

        return institutes[index].get();
    }

    // Removes an institute by its number in the list.
    // Function for removing an institute by number.
    bool removeInstituteByNumber(int numberInList) {
        int index = numberInList - 1;

        if (index < 0 || index >= static_cast<int>(institutes.size())) {
            return false;
        }

        institutes.erase(institutes.begin() + index);
        return true;
    }

    // Searches for an auditorium with the specified number across all institutes.
    // Function for searching an auditorium across all institutes.
    void findAuditoriumInAllInstitutes(int auditoriumNumber) const {
        std::vector<AuditoriumSearchResult> results;

        for (const auto& institute : institutes) {
            institute->findAuditoriums(auditoriumNumber, results);
        }

        if (results.empty()) {
            std::wcout << L"Аудитория с номером " << auditoriumNumber
                << L" не найдена ни в одном институте.\n";
            return;
        }

        std::wcout << L"\nНайдены аудитории с номером "
            << auditoriumNumber << L":\n";

        for (const auto& result : results) {
            std::wcout << L"Институт: " << result.instituteName
                << L", здание № " << result.buildingNumber
                << L", аудитория № " << result.auditoriumNumber
                << L", мест: " << result.seats << L"\n";
        }
    }

    // Prints all institutes, their buildings, and auditoriums.
    // Function for printing the entire structure.
    void printAllInstitutesFull() const {
        if (institutes.empty()) {
            std::wcout << L"\nСписок институтов пуст.\n";
            return;
        }

        std::wcout << L"\nСписок институтов и их структура:\n";
        std::wcout << L"=============================================\n";

        for (size_t i = 0; i < institutes.size(); ++i) {
            std::wcout << L"\nИнститут №" << i + 1 << L": "
                << institutes[i]->getName() << L"\n";
            std::wcout << L"---------------------------------------------\n";

            institutes[i]->printBuildingsOnly();
        }
    }
};

// Clears the input stream after errors or before reading a line.
// Function for clearing input.
void clearInput() {
    std::wcin.clear();
    std::wcin.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');
}

// Safe integer input.
// If the user enters a non-number, the program asks to repeat the input.
// Function for integer input.
int readInt(const std::wstring& prompt) {
    int value;

    while (true) {
        std::wcout << prompt;

        if (std::wcin >> value) {
            return value;
        }

        std::wcout << L"Ошибка ввода. Введите целое число.\n";
        clearInput();
    }
}

// Input of a string with spaces.
// Function for string input.
std::wstring readLine(const std::wstring& prompt) {
    std::wcout << prompt;
    clearInput();

    std::wstring value;
    std::getline(std::wcin, value);

    return value;
}

// Asks the user to enter an institute number and returns the selected institute.
// Function for selecting an institute.
Institute* chooseInstitute(InstituteSystem& system) {
    if (system.isEmpty()) {
        std::wcout << L"\nСписок институтов пуст. Сначала создайте институт.\n";
        return nullptr;
    }

    int number = readInt(L"Введите номер института: ");

    Institute* institute = system.getInstituteByNumber(number);

    if (!institute) {
        std::wcout << L"Ошибка: института с таким номером нет.\n";
        return nullptr;
    }

    return institute;
}

// Prints the result of adding an auditorium.
// Function for printing the result of adding an auditorium.
void printAddAuditoriumResult(AddAuditoriumResult result) {
    if (result == AddAuditoriumResult::Success) {
        std::wcout << L"Аудитория добавлена.\n";
    }
    else if (result == AddAuditoriumResult::BuildingNotFound) {
        std::wcout << L"Ошибка: учебное здание с таким номером не найдено.\n";
    }
    else if (result == AddAuditoriumResult::AuditoriumAlreadyExists) {
        std::wcout << L"Ошибка: такая аудитория уже существует. Попробуйте ввести другую.\n";
    }
    else if (result == AddAuditoriumResult::InvalidSeats) {
        std::wcout << L"Ошибка: количество мест должно быть больше нуля.\n";
    }
}

// Automatically creates demo institutes, buildings, and auditoriums.
// Needed for quick program testing.
// Function for filling the system with demo data.
void fillDemoData(InstituteSystem& system) {
    system.addInstitute(L"ИКТЗИ");
    system.addInstitute(L"КАИ");
    system.addInstitute(L"МГУ");

    Institute* institute1 = system.getInstituteByNumber(1);
    Institute* institute2 = system.getInstituteByNumber(2);
    Institute* institute3 = system.getInstituteByNumber(3);

    if (institute1) {
        institute1->addBuilding(1);
        institute1->addBuilding(2);
        institute1->addAuditorium(1, 101, 30);
        institute1->addAuditorium(1, 102, 25);
        institute1->addAuditorium(2, 201, 40);
    }

    if (institute2) {
        institute2->addBuilding(7);
        institute2->addBuilding(8);
        institute2->addAuditorium(7, 333, 25);
        institute2->addAuditorium(7, 334, 20);
        institute2->addAuditorium(8, 401, 50);
    }

    if (institute3) {
        institute3->addBuilding(5);
        institute3->addAuditorium(5, 501, 60);
    }

    std::wcout << L"Демонстрационные данные добавлены.\n";
}

// Runs a small performance test.
// Adds 100 buildings and 5000 auditoriums.
// Function for performance testing.
void benchmark() {
    Institute institute(L"Тестовый институт");

    const int buildingsCount = 100;
    const int auditoriumsPerBuilding = 50;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 1; i <= buildingsCount; ++i) {
        institute.addBuilding(i);

        for (int j = 1; j <= auditoriumsPerBuilding; ++j) {
            institute.addAuditorium(i, i * 1000 + j, 20 + (j % 40));
        }
    }

    auto finish = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = finish - start;

    std::wcout << L"Добавление " << buildingsCount << L" зданий и "
        << buildingsCount * auditoriumsPerBuilding
        << L" аудиторий заняло " << elapsed.count() << L" мс.\n";
}

// Main program function.
// Contains the user menu and calls the required operations.
// Function for starting the program and processing the menu.
int main() {
    setupConsoleEncoding();

    InstituteSystem system;
    int choice = -1;

    do {
        std::wcout << L"\n===== МЕНЮ =====\n";
        std::wcout << L"1. Создать институт\n";
        std::wcout << L"2. Показать все институты и их структуру\n";
        std::wcout << L"3. Переименовать институт\n";
        std::wcout << L"4. Удалить институт\n";
        std::wcout << L"5. Добавить учебное здание в институт\n";
        std::wcout << L"6. Удалить учебное здание из института\n";
        std::wcout << L"7. Добавить аудиторию в здание\n";
        std::wcout << L"8. Удалить аудиторию из здания\n";
        std::wcout << L"9. Найти аудиторию во всех институтах\n";
        std::wcout << L"10. Очистить всю структуру\n";
        std::wcout << L"11. Сохранить институт в файл\n";
        std::wcout << L"12. Загрузить институт из файла\n";
        std::wcout << L"13. Заполнить всё демонстрационными данными\n";
        std::wcout << L"14. Выполнить небольшой тест производительности\n";
        std::wcout << L"0. Выход\n";
        std::wcout << L"Выбор: ";

        if (!(std::wcin >> choice)) {
            clearInput();
            choice = -1;
        }

        if (choice == 1) {
            // Creating a new institute.
            // Menu function: creating an institute.
            std::wstring name = readLine(L"Введите название института: ");
            system.addInstitute(name);
            std::wcout << L"Институт создан.\n";
        }
        else if (choice == 2) {
            
            // Menu function: viewing the entire structure.
            system.printAllInstitutesFull();
        }
        else if (choice == 3) {
            // Renaming the selected institute.
            // Menu function: renaming an institute.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                std::wstring name = readLine(L"Введите новое название института: ");
                institute->setName(name);
                std::wcout << L"Название института изменено.\n";
            }
        }
        else if (choice == 4) {
            // Deleting the selected institute.
            // Menu function: deleting an institute.
            if (system.isEmpty()) {
                std::wcout << L"Список институтов пуст.\n";
            }
            else {
                int number = readInt(L"Введите номер института для удаления: ");

                if (system.removeInstituteByNumber(number)) {
                    std::wcout << L"Институт удалён.\n";
                }
                else {
                    std::wcout << L"Ошибка: института с таким номером нет.\n";
                }
            }
        }
        else if (choice == 5) {
            // Adding a building to the selected institute.
            // Menu function: adding a building.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                int number = readInt(L"Номер здания: ");

                if (institute->addBuilding(number)) {
                    std::wcout << L"Здание добавлено.\n";
                }
                else {
                    std::wcout << L"Ошибка: здание с таким номером уже существует.\n";
                }
            }
        }
        else if (choice == 6) {
            // Deleting a building from the selected institute.
            // Menu function: deleting a building.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                int number = readInt(L"Номер здания: ");

                if (institute->removeBuilding(number)) {
                    std::wcout << L"Здание удалено.\n";
                }
                else {
                    std::wcout << L"Здание не найдено.\n";
                }
            }
        }
        else if (choice == 7) {
            // Adding an auditorium to a building of the selected institute.
            // Menu function: adding an auditorium.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                int buildingNumber = readInt(L"Номер здания: ");
                int auditoriumNumber = readInt(L"Номер аудитории: ");
                int seats = readInt(L"Количество мест: ");

                AddAuditoriumResult result =
                    institute->addAuditorium(buildingNumber, auditoriumNumber, seats);

                printAddAuditoriumResult(result);
            }
        }
        else if (choice == 8) {
            // Deleting an auditorium from a building of the selected institute.
            // Menu function: deleting an auditorium.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                int buildingNumber = readInt(L"Номер здания: ");
                int auditoriumNumber = readInt(L"Номер аудитории: ");

                if (institute->removeAuditorium(buildingNumber, auditoriumNumber)) {
                    std::wcout << L"Аудитория удалена.\n";
                }
                else {
                    std::wcout << L"Аудитория не найдена.\n";
                }
            }
        }
        else if (choice == 9) {
            // Searching for an auditorium across all institutes.
            // Menu function: searching for an auditorium.
            if (system.isEmpty()) {
                std::wcout << L"Список институтов пуст. Поиск невозможен.\n";
            }
            else {
                int auditoriumNumber = readInt(L"Введите номер аудитории для поиска: ");
                system.findAuditoriumInAllInstitutes(auditoriumNumber);
            }
        }
        else if (choice == 10) {
            // Completely clearing the entire structure.
            // Menu function: clearing the entire structure.
            if (system.isEmpty()) {
                std::wcout << L"Структура уже пустая.\n";
            }
            else {
                int confirm = readInt(L"Удалить все институты, здания и аудитории? 1 - да, 0 - нет: ");

                if (confirm == 1) {
                    system.clearAll();
                    std::wcout << L"Вся структура очищена.\n";
                }
                else {
                    std::wcout << L"Очистка отменена.\n";
                }
            }
        }
        else if (choice == 11) {
            // Saving the selected institute to a file.
            // Menu function: saving to a file.
            Institute* institute = chooseInstitute(system);

            if (institute) {
                std::wstring fileName = readLine(L"Имя файла: ");

                if (institute->saveToFile(fileName)) {
                    std::wcout << L"Данные сохранены.\n";
                }
                else {
                    std::wcout << L"Ошибка сохранения.\n";
                }
            }
        }
        else if (choice == 12) {
            // Loading an institute from a file.
            // Menu function: loading from a file.
            std::wstring fileName = readLine(L"Имя файла: ");

            auto loadedInstitute = std::make_unique<Institute>();

            if (loadedInstitute->loadFromFile(fileName)) {
                system.addLoadedInstitute(std::move(loadedInstitute));
                std::wcout << L"Институт загружен из файла.\n";
            }
            else {
                std::wcout << L"Ошибка загрузки.\n";
            }
        }
        else if (choice == 13) {
            // Automatic filling with demo data.
            // Menu function: demo data filling.
            fillDemoData(system);
        }
        else if (choice == 14) {
            // Performance test.
            // Menu function: performance test.
            benchmark();
        }

    } while (choice != 0);

    return 0;
}
