#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdio>
using namespace std;

//struct Man {
//    string name;
//    string surname;
//};
//
//struct Woman {
//    string name;
//    string surname;
//};
//
//struct WorkerZags {
//    string name;
//    string surname;
//};
//
//struct Family {
//    vector<Man> men;
//    vector<Woman> women;
//    vector<WorkerZags> workerzags;
//    string application;
//    string applicationdate;
//};

struct Subject {
    int id;
    string mansurname;
    string manname;
    string womansurname;
    string womanname;
    string workersurname;
    string workername;
    string application;
    string applicationdate;
};

int count = 0;

// Функция для создания файла с заданной структурой
void createFile(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        file << "Id, Фамилия мужчины, Имя мужчины, Фамилия Женщины, Имя женщины, Фамилия работника ЗАГСа, Имя работника ЗАГСа, Тип заявки, Дата заявки\n";
        file.close();
        cout << "Файл \"" << filename << "\" успешно создан.\n";
    }
    else {
        cout << "Ошибка: не удалось создать файл.\n";
    }
}

// Функция для добавления нового предмета в файл
void addSubject(const Subject& subject, const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << subject.id << "," << subject.mansurname << "," << subject.manname << "," << subject.womansurname << "," << subject.womanname << ","
            << subject.workersurname << "," << subject.workername << "," << subject.application << ","
            << subject.applicationdate << "\n";
        file.close();
        cout << "Предмет добавлен в архив.\n";
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для вывода всех предметов из файла
void displaySchedule(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        cout << "Архивы:\n";
        while (getline(file, line)) {
            cout << line << endl;
        }
        file.close();
    }
    else {
        cout << "Архив пуст пусто.\n";
    }
}

// Функция для удаления файла
void deleteFile(const string& filename) {
    if (remove(filename.c_str()) != 0) {
        cout << "Ошибка: не удалось удалить файл.\n";
    }
    else {
        cout << "Файл успешно удален.\n";
    }
}

// Функция для добавления нового столбца в файл
void addColumn(const string& filename, const string& columnName) {
    ifstream inFile(filename);
    if (inFile.is_open()) {
        string line;
        getline(inFile, line);
        line += "," + columnName;
        inFile.close();

        ofstream outFile(filename);
        outFile << line << endl;
        outFile.close();

        cout << "Столбец \"" << columnName << "\" успешно добавлен в файл \"" << filename << "\".\n";
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для удаления столбца из файла
void removeColumn(const string& filename, const string& columnName) {
    ifstream inFile(filename);
    if (inFile.is_open()) {
        string line;
        getline(inFile, line);
        size_t pos = line.find(columnName);
        if (pos != string::npos) {
            size_t startPos = pos;
            size_t endPos = line.find(",", pos);
            if (endPos == string::npos) {
                endPos = line.length();
            }
            line.erase(startPos, endPos - startPos + 1);
        }
        inFile.close();

        ofstream outFile(filename);
        outFile << line << endl;

        while (getline(inFile, line)) {
            size_t pos = line.find(columnName);
            if (pos != string::npos) {
                size_t startPos = pos;
                size_t endPos = line.find(",", pos);
                if (endPos == string::npos) {
                    endPos = line.length();
                }
                line.erase(startPos, endPos - startPos + 1);
            }
            outFile << line << endl;
        }

        outFile.close();

        cout << "Столбец \"" << columnName << "\" успешно удален из файла \"" << filename << "\".\n";
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для поиска предмета по фамилии мужчины
void searchByMansurname(const string& filename, const string& mansurname) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        bool found = false;
        cout << "Результаты поиска для фамилии мужчины \"" << mansurname << "\":\n";
        while (getline(file, line)) {
            size_t pos = line.find(mansurname);
            if (pos != string::npos) {
                cout << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Фамилия \"" << mansurname << "\" не найдена.\n";
        }
        file.close();
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для поиска предмета по фамилии женщины
void searchByWomansurname(const string& filename, int womansurname) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        bool found = false;
        cout << "Результаты поиска для курса " << womansurname << ":\n";
        while (getline(file, line)) {
            size_t pos = line.find(to_string(womansurname) + ",");
            if (pos != string::npos) {
                cout << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Фамилия " << womansurname << " не найдены.\n";
        }
        file.close();
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для поиска предмета по заявке
void searchByApplication(const string& filename, const string& application) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        bool found = false;
        cout << "Результаты поиска для заявки \"" << application << "\":\n";
        while (getline(file, line)) {
            size_t pos = line.find(application);
            if (pos != string::npos) {
                cout << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Заявка \"" << application << "\" не найдены.\n";
        }
        file.close();
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}

// Функция для поиска по id
void searchById(const string& filename, const int& id) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        bool found = false;
        cout << "Результаты поиска для id \"" << id << "\":\n";
        while (getline(file, line)) {
            size_t pos = line.find(id);
            if (pos != string::npos) {
                cout << line << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Заявка \"" << id << "\" не найдены.\n";
        }
        file.close();
    }
    else {
        cout << "Ошибка: не удалось открыть файл.\n";
    }
}



int main() {
    setlocale(LC_ALL, "rus");
    int choice;
    string filename = "zags.txt";
    int count = 0;
    // Перед началом работы проверяем, существует ли файл с расписанием. Если нет, создаем его.
    ifstream file(filename);
    if (!file.is_open()) {
        createFile(filename);
    }
    file.close();

    do {
        cout << "\nМеню:\n";
        cout << "1. Добавить семью\n";
        cout << "2. Просмотреть семьи\n";
        cout << "3. Удалить файл\n";
        cout << "4. Добавить столбец в файл\n";
        cout << "5. Удалить столбец из файла\n";
        cout << "6. Поиск по фамилии мужчины\n";
        cout << "7. Поиск по фамилии женщины\n";
        cout << "8. Поиск по типу заявки\n";
        cout << "9. Поиск по Id\n";
        cout << "10. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            Subject subject;
            cout << "Id: " << count << endl;
            cout << "Введите Фамилию мужчины: ";
            cin >> subject.mansurname;
            cout << "Введите имя мужчины: ";
            cin >> subject.manname;
            cout << "Введите фамилию женщины: ";
            cin >> subject.womansurname;
            cout << "Введите имя женщины: ";
            cin >> subject.womanname;
            cout << "Введите фамилию работника: ";
            cin >> subject.workersurname;
            cout << "Введите имя работника: ";
            cin >> subject.workername;
            cout << "Введите тип заявки (брак(brack), развод(razvod)): ";
            cin >> subject.application;
            cout << "Введите дату заявки: ";
            cin >> subject.applicationdate;
            addSubject(subject, filename);
            break;
        }
        case 2:
            displaySchedule(filename);
            break;
        case 3:
            deleteFile(filename);
            break;
        case 4: {
            string columnName;
            cout << "Введите имя нового столбца: ";
            cin >> columnName;
            addColumn(filename, columnName);
            break;
        }
        case 5: {
            string columnName;
            cout << "Введите имя столбца для удаления: ";
            cin >> columnName;
            removeColumn(filename, columnName);
            break;
        }
        case 6: {
            string mansurname;
            cout << "Введите фамилию мужчины для поиска: ";
            cin >> mansurname;
            searchByMansurname(filename, mansurname);
            break;
        }
        case 7: {
            int womansurname;
            cout << "Введите фамилию женщины для поиска: ";
            cin >> womansurname;
            searchByWomansurname(filename, womansurname);
            break;
        }
        case 8: {
            string application;
            cout << "Введите заявку для поиска: ";
            cin >> application;
            searchByApplication(filename, application);
            break;
        }
        case 9: {
            int id;
            cout << "Введите номер Id: ";
            cin >> id;
            searchById(filename, id);
            break;
        }
        case 10:
            cout << "До свидания!\n";
            break;
        default:
            cout << "Неверный выбор. Попробуйте еще раз.\n";
        }
    } while (choice != 6);

    return 0;
}