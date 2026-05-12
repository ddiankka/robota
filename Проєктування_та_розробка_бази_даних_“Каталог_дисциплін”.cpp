#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Discipline {
    int id;
    string code;         
    string name;         
    string department;   
    int credits;          
    int hours_lecture;     
    int hours_practice;   
    int hours_lab;        
    string control_type;   
    string description;    
};

class DisciplineCatalog {
public:
    vector<Discipline> disciplines;
    int next_id = 1;

    void load() {
        ifstream file("catalog_disciplines.txt");
        if (!file.is_open()) return;

        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            Discipline d;
            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            size_t pos3 = line.find('|', pos2 + 1);
            size_t pos4 = line.find('|', pos3 + 1);
            size_t pos5 = line.find('|', pos4 + 1);
            size_t pos6 = line.find('|', pos5 + 1);
            size_t pos7 = line.find('|', pos6 + 1);
            size_t pos8 = line.find('|', pos7 + 1);

            if (pos1 == string::npos) continue;

            d.id = stoi(line.substr(0, pos1));
            d.code = line.substr(pos1 + 1, pos2 - pos1 - 1);
            d.name = line.substr(pos2 + 1, pos3 - pos2 - 1);
            d.department = line.substr(pos3 + 1, pos4 - pos3 - 1);
            d.credits = stoi(line.substr(pos4 + 1, pos5 - pos4 - 1));
            d.hours_lecture = stoi(line.substr(pos5 + 1, pos6 - pos5 - 1));
            d.hours_practice = stoi(line.substr(pos6 + 1, pos7 - pos6 - 1));
            d.hours_lab = stoi(line.substr(pos7 + 1, pos8 - pos7 - 1));
            d.control_type = line.substr(pos8 + 1);

            if (d.id >= next_id) next_id = d.id + 1;
            disciplines.push_back(d);
        }
        cout << "Каталог дисциплін завантажено з файлу.\n";
    }

    void save() {
        ofstream file("catalog_disciplines.txt");
        file << "# Каталог дисциплін\n";
        file << "# id|code|name|department|credits|lecture|practice|lab|control_type\n\n";

        for (const auto& d : disciplines) {
            file << d.id << "|" << d.code << "|" << d.name << "|" << d.department << "|"
                 << d.credits << "|" << d.hours_lecture << "|" << d.hours_practice << "|"
                 << d.hours_lab << "|" << d.control_type << "\n";
        }
        cout << "Каталог збережено у файл catalog_disciplines.txt\n";
    }

    void add_discipline() {
        Discipline d;
        d.id = next_id++;

        cout << "\n=== Додавання нової дисципліни ===\n";
        cout << "Код дисципліни: "; cin >> d.code;
        cin.ignore();
        cout << "Назва дисципліни: "; getline(cin, d.name);
        cout << "Кафедра: "; getline(cin, d.department);
        cout << "Кредити (ECTS): "; cin >> d.credits;
        cout << "Години лекцій: "; cin >> d.hours_lecture;
        cout << "Години практичних: "; cin >> d.hours_practice;
        cout << "Години лабораторних: "; cin >> d.hours_lab;
        cin.ignore();
        cout << "Форма контролю (екзамен/залік/курсова): "; getline(cin, d.control_type);

        disciplines.push_back(d);
        cout << "Дисципліну успішно додано (ID: " << d.id << ")\n";
        save();
    }

    void list_all() const {
        cout << "\n=== Каталог дисциплін ===\n";
        cout << left << setw(4) << "ID" 
             << setw(10) << "Код" 
             << setw(45) << "Назва" 
             << setw(20) << "Кафедра" 
             << setw(8) << "Кредити" 
             << setw(10) << "Лекції" 
             << setw(12) << "Практика" 
             << setw(12) << "Лабораторні" 
             << "Контроль\n";
        cout << string(130, '-') << "\n";

        for (const auto& d : disciplines) {
            cout << left << setw(4) << d.id
                 << setw(10) << d.code
                 << setw(45) << d.name.substr(0, 42)
                 << setw(20) << d.department
                 << setw(8) << d.credits
                 << setw(10) << d.hours_lecture
                 << setw(12) << d.hours_practice
                 << setw(12) << d.hours_lab
                 << d.control_type << "\n";
        }
    }

    void search_by_code() const {
        string code;
        cout << "\nВведіть код дисципліни: ";
        cin >> code;

        for (const auto& d : disciplines) {
            if (d.code == code) {
                cout << "\nЗнайдено:\n";
                cout << "ID: " << d.id << "\n";
                cout << "Код: " << d.code << "\n";
                cout << "Назва: " << d.name << "\n";
                cout << "Кафедра: " << d.department << "\n";
                cout << "Кредити: " << d.credits << "\n";
                cout << "Години: " << d.hours_lecture << " (лек) + " 
                     << d.hours_practice << " (практ) + " 
                     << d.hours_lab << " (лаб)\n";
                cout << "Контроль: " << d.control_type << "\n";
                return;
            }
        }
        cout << "Дисципліну з кодом " << code << " не знайдено.\n";
    }

    void search_by_department() const {
        string dept;
        cout << "\nВведіть назву кафедри: ";
        cin.ignore();
        getline(cin, dept);

        cout << "\nДисципліни кафедри \"" << dept << "\":\n";
        bool found = false;
        for (const auto& d : disciplines) {
            if (d.department == dept) {
                cout << d.code << " - " << d.name << " (" << d.credits << " кредитів)\n";
                found = true;
            }
        }
        if (!found) cout << "Дисципліни не знайдено.\n";
    }

    void delete_discipline() {
        int id;
        cout << "\nВведіть ID дисципліни для видалення: ";
        cin >> id;

        auto it = find_if(disciplines.begin(), disciplines.end(),
                          [id](const Discipline& d) { return d.id == id; });

        if (it != disciplines.end()) {
            cout << "Видалено: " << it->code << " - " << it->name << "\n";
            disciplines.erase(it);
            save();
        } else {
            cout << "Дисципліну з ID " << id << " не знайдено.\n";
        }
    }
};

int main() {
    DisciplineCatalog catalog;
    catalog.load();

    cout << "=== СИСТЕМА \"КАТАЛОГ ДИСЦИПЛІН\" ===\n";

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Додати нову дисципліну\n";
        cout << "2. Переглянути весь каталог\n";
        cout << "3. Пошук за кодом дисципліни\n";
        cout << "4. Пошук за кафедрою\n";
        cout << "5. Видалити дисципліну\n";
        cout << "0. Вихід\n";
        cout << "Виберіть дію: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: catalog.add_discipline(); break;
            case 2: catalog.list_all(); break;
            case 3: catalog.search_by_code(); break;
            case 4: catalog.search_by_department(); break;
            case 5: catalog.delete_discipline(); break;
            case 0:
                catalog.save();
                cout << "\nДо побачення! Дані збережено.\n";
                return 0;
            default:
                cout << "Невірний вибір!\n";
        }
    }
}